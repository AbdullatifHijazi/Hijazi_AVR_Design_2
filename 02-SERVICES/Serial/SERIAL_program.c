/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   2 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/



/*Include libraries*/
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"


/*include MCAL APIs*/
#include    "../../04-MCAL/USART/USART_interface.h"
#include    "../../04-MCAL/CRC/CRC_interface.h"


/*Include HAL APIs*/


/*Include Service APIs*/
#include    "../../02-SERVICES/FreeRTOS/FreeRTOS.h"
#include    "../../02-SERVICES/FreeRTOS/timers.h"

/*Include own Driver header files*/
#include    "SERIAL_interface.h"
#include    "SERIAL_config.h"
#include    "SERIAL_private.h"




/***************************************************************************
 *
 * Function Name :  SERIAL_voidInit
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function to initialize all data and resources
 *                  concerned with the serial.
 *
 ***************************************************************************/
void SERIAL_voidInit(void)
{
    /*Initialize the UART with 256000 baud-rate*/
    UART_CfgData UART3_Init={
                           BAUD_RATE_256000,
                           UART_EIGHT_DATA_BITS,
                           UART_NO_PARITY
        };
    USART_voidInit(UART3, &UART3_Init);
    /*Setting the call back function of the interrupt */
    USART_voidSetReceiveCallBack(USART3_INTERRUPT,
                                 SERIAL_voidReceivigHandler);
    USART_voidSetTransmitCallBack(USART3_INTERRUPT,
                                  SERIAL_voidSendingHandler);
    /*Enable the interrupt of the sending and receiving*/
    USART_voidEnableInterrupt(UART3,UART_TX_INTERRUPT_ENABLE);
    USART_voidEnableInterrupt(UART3,UART_RX_INTERRUPT_ENABLE);
    /*create the timer of timeout to be 1 SEC*/
    TimeoutTimerHandle=xTimerCreate(NULL,               /*Timer Name to be identified in debugging*/
                                    pdMS_TO_TICKS(1000),/*number of ticks that should the interrupt fires at*/
                                    pdFALSE,            /*Auto Reload*/
                                    NULL,          /*timer ID to be used if the same callback function is used to multiple timers*/
                                    SERIAL_voidReceivingTimeout);/*Callback function to be called at the timeout occurerd*/

}


/***************************************************************************
 *
 * Function Name :  SERIAL_voidReceivigHandler
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Private
 *--------------------------------------------------------------------------
 * Description   :  this function to be passed to the call back of the
 *                  receive interrupt to handle the receiving of command
 *
 ***************************************************************************/
static void SERIAL_voidReceivigHandler(u8 Copy_u8ReceivedChar )
{
    //taskENTER_CRITICAL();
    switch (UART3_Data.Status.ReceivingState)
    {
        /*this case is meant to handle the start of the frame which is
         * AT+ as we use the AT command*/
        case WAITING_FOR_FRAME_START:
            if  ( Copy_u8ReceivedChar == FRAME_START[UART3_Data.RxIndex] )
            {   /*increment the index if the sequence is correctly received*/
                UART3_Data.RxIndex++;
                /*if All the start frame had been received correctly switch to the next case
                 *so that the data can be stored to the buffer*/
                if (UART3_Data.RxIndex == INDEX_OF_FRAME_START_HAD_BEEN_REACHED)
                {
                    /*change the status and switch the state and return the index */
                    UART3_Data.RxIndex = 0 ;
                    UART3_Data.Status.RxStatus  = RECEIVING_IN_PROGRESS ;
                    UART3_Data.Status.ReceivingState = WAITING_FOR_DATA ;
                    /*Start a timer that if the receiving has lost to turn back the parameters */
                    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
                    xTimerStartFromISR(TimeoutTimerHandle,&xHigherPriorityTaskWoken);
                }
            }
            else
                /*in case of the sequence is lost return the index to the intial state */
                UART3_Data.RxIndex = 0;
            break;

        /*this case is meant to handle the receiving char after receiving the correct sequence */
        case WAITING_FOR_DATA:
        {
            if(UART3_Data.RxBuffer[UART3_Data.RxIndex-1] == CR &&
                    Copy_u8ReceivedChar == LF )
            {
                /*the Frame has been successfully received*/
                UART3_Data.RxBuffer[UART3_Data.RxIndex-1] = STRING_TERMINATION ;
                UART3_Data.Status.RxStatus = RECEIVING_IS_IDLE ;

                /*Stop the Timeout Timer*/
                BaseType_t xHigherPriorityTaskWoken = pdFALSE;
                xTimerStopFromISR(TimeoutTimerHandle,&xHigherPriorityTaskWoken);
                UART3_Data.Status.ReceivingState = WAITING_FOR_FRAME_START ;

                /*Calculate the CRC for the frame to check the data is correct*/
                u8 FrameStatus = SERIAL_NEW_FRAME ;
#ifdef USE_CRC
                if(CRC_u8Calculate8BitArray(UART3_Data.RxBuffer,CRC_INDEX)
                        != UART3_Data.RxBuffer[CRC_INDEX] )
                    FrameStatus = SERIAL_WRONG_CRC;
#endif
                UART3_Data.RxIndex = 0 ;

                /*Send an event to the machine with the frame status*/
                if(FrameReceivedHandler != NULL)
                    FrameReceivedHandler(FrameStatus,UART3_Data.RxBuffer[MESSAGE_ID_INDEX]);
                break;
            }
            /*if it isn't the end of the frame store the data and increment the index */
            UART3_Data.RxBuffer[UART3_Data.RxIndex] = Copy_u8ReceivedChar ;
            UART3_Data.RxIndex++ ;
        }
            break;


    }
    //taskEXIT_CRITICAL();
}


/***************************************************************************
 *
 * Function Name :  SERIAL_voidSendingHandler
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Private
 *--------------------------------------------------------------------------
 * Description   :  this function to be passed to the call back of the
 *                  transmit interrupt to handle the asynchronous transmission
 *
 ***************************************************************************/
static void SERIAL_voidSendingHandler(void)
{
    /*Check that if it is the end of the frame */
    if (UART3_Data.TxBuffer[++UART3_Data.TxIndex]==STRING_TERMINATION)
    {
        /*if it is the end of the frame return the status to available*/
        UART3_Data.Status.TxStatus = SERIAL_IS_AVAILABILE ;
        UART3_Data.TxIndex = 0 ;
        /*we can add a function to be run at the end of the frame */
    }
    else
    {
        /*if it is not the end of the frame increment the index and send
         * the next byte of the frame  */
        //UART3_Data.TxIndex++;
        USART_voidSendByteAsynch(UART3, UART3_Data.TxBuffer[UART3_Data.TxIndex]);
    }

}


/***************************************************************************
 *
 * Function Name :  SERIAL_u8CheckReceiving
 * Parameters    :  None.
 * Return        :  receiving status,1 if receiving in progress 0 if not.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function checks the status of the receiving if the
 *                  user wants to know if there is a command is being
 *                  received or not.
 *
 ***************************************************************************/
inline u8 SERIAL_u8CheckReceiving(void)
{
    return UART3_Data.Status.RxStatus;
}


/***************************************************************************
 *
 * Function Name :  SERIAL_u8CheckSendingAvailability
 * Parameters    :  None.
 * Return        :  sending status,1 if sending in progress 0 if not.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function checks the status of the sending if the user
 *                  wants to know if there is a command is being
 *                  transmitted or not.
 *
 ***************************************************************************/
inline u8 SERIAL_u8CheckSendingAvailability(void)
{
    return UART3_Data.Status.TxStatus;
}


/***************************************************************************
 *
 * Function Name : SERIAL_u8SendFrameAsynch
 * Parameters    : pointer to the frame to be sent.
 * Return        : the status of the operation if 1 succeeded 0 failed.
 * Scope         : Public
 *--------------------------------------------------------------------------
 * Description   : this function used to send a frame asynchronous and
 *                 doesn't have to wait for the UART to complete the
 *                 operation it runs based on interrupts
 *
 ***************************************************************************/
u8 SERIAL_u8SendFrameAsynch(u8 Copy_ptrFrame[])
{
    u8 Local_u8Return = SERIAL_OPERATION_FAILED ;
    /*Check that there is no frame is proceeded */
    if (SERIAL_u8CheckSendingAvailability() == SERIAL_IS_AVAILABILE)
    {
        /*Return the TX index to its initial state and change the state of the tx to be busy*/
        UART3_Data.Status.TxStatus = SERIAL_IS_BUSY ;
        UART3_Data.TxIndex = 0 ;
        /*Copy the content of the frame to the buffer
         *  and assign a termination to the buffer to be an indication that the frame is ended*/
        u8 Local_u8FrameIndex=0;
        for(Local_u8FrameIndex =0 ;Copy_ptrFrame[Local_u8FrameIndex];Local_u8FrameIndex++)
            UART3_Data.TxBuffer[Local_u8FrameIndex]=Copy_ptrFrame[Local_u8FrameIndex];
        UART3_Data.TxBuffer[Local_u8FrameIndex] = STRING_TERMINATION ;
        /*Send the first byte of the frame*/
        USART_voidSendByteAsynch(UART3, UART3_Data.TxBuffer[UART3_Data.TxIndex]);
        /*Change the status of the return that the operation has successfully done*/
        Local_u8Return = SERIAL_FRAME_IS_PROCEEDED;
    }
    return Local_u8Return ;

}


/***************************************************************************
 *
 * Function Name : SERIAL_voidReceivingTimeout
 * Parameters    : TimerHandle
 * Return        : None
 * Scope         : Public
 *--------------------------------------------------------------------------
 * Description   : This Function to called when a receiving timeout occurred
 *                 to return the data of the receiving in structure to
 *                 initial state.
 *
 ***************************************************************************/
static void SERIAL_voidReceivingTimeout(TimerHandle_t Timer)
{
    /*return the all the data */
    UART3_Data.RxIndex = RECEIVING_IS_IDLE;
    UART3_Data.RxBuffer[UART3_Data.RxIndex]=STRING_TERMINATION;
    UART3_Data.Status.RxStatus  = RECEIVING_IS_IDLE ;
    /*Raise a flag that a timeout had been occurred if the user want to check */
    UART3_Data.Status.RxTimeout = TIMEOUT_OCCURRED  ;
    /*Return the state of the receiving to wait for frame start*/
    UART3_Data.Status.ReceivingState = WAITING_FOR_FRAME_START ;
    /*Send an event to indicate that a timeout has occurred*/
    FrameReceivedHandler(SERIAL_RECEIVING_TIMEOUT,NULL);

}


/***************************************************************************
 *
 * Function Name : SERIAL_voidSetReceivedFrameCallback
 * Parameters    : void (*FPTR)(void)
 * Return        : None
 * Scope         : Public
 *--------------------------------------------------------------------------
 * Description   : this function is used to set the callback function to be
 *                 executed when a new frame is received.
 *
 ***************************************************************************/
void SERIAL_voidSetReceivedFrameCallback(void (*Copy_Fptr)(u8,u8))
{
    FrameReceivedHandler = Copy_Fptr ;
}


/***************************************************************************
 *
 * Function Name : SERIAL_u8ptrGetReceivingBuffer
 * Parameters    : None
 * Return        : pointer to the receiving buffer
 * Scope         : Public
 *--------------------------------------------------------------------------
 * Description   : this function is used to get the pointer of the receiving
 *                 buffer so that the user can access the received data.
 *
 ***************************************************************************/
u8* SERIAL_u8ptrGetReceivingBuffer(void)
{
    return UART3_Data.RxBuffer;
}

