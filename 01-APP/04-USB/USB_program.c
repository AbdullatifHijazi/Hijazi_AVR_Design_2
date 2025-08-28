/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   11 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/




/*Include libraries*/
#include    <STD_TYPES.h>
#include    <BIT_MATH.h>
#include    <UTILES.h>


/*include MCAL APIs*/
#include    <USART_interface.h>
#include    <RTC_interface.h>

/*Include HAL APIs*/


/*Include Service APIs*/
#include    <FreeRTOS.h>
#include    <task.h>
#include    <queue.h>
#include    <FSM_interface.h>
#include    <SERIAL_interface.h>

/*Include APP APIs*/


/*Include own driver header*/
#include    <USB_interface.h>
#include    <USB_private.h>
#include    <USB_config.h>




/***************************************************************************
 *
 * Function Name :  USB_voidInit
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function is meant to initialize the USB Module.
 *
 ***************************************************************************/
void USB_voidInit(void)
{
    /*Initialize the Serial Module*/
    SERIAL_voidInit();
    /*Create the State machine task*/
    FSM_voidCreateMachine(&USB_Machine,
                          USB_TASK_PRIORITY,
                          USB_STACK_DEPTH,
                          USB_FrameHandling,
                          "USB");
    /*Set the callback of receiving a new frame*/
    SERIAL_voidSetReceivedFrameCallback(USB_voidNewFrameReceivedHandler);

}


/***************************************************************************
 *
 * Function Name :  USB_FrameHandling
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this state is meant to analyze frames and execute the right
 *                  action to be done.
 *
 ***************************************************************************/
FSM_STATE(USB_FrameHandling)
{
    switch (EVENT_ID)
    {
        case EV_NEW_FRAME_RECEIVED:
            /*!TODO : to check the CRC of the frame and decide if correct
             * if not correct break the state and not to execute any thing*/
//            SERIAL_u8SendFrameAsynch("AT+BT_7CH_V01\r\n");
            switch (EVENT_ARG)
            {
                case START_MESSAGE:
                   /*!TODO : to respond with the version of BT*/
                    SERIAL_u8SendFrameAsynch("AT+BT_7CH_V01\r\n");
                    break;

                case RTC_CALIBRATE_MESSAGE:
                    /*!TODO : Respond with ACK and analyze the frame to the current
                     *  time and date */
                {
#define RTC_DATA_INDEX  1
                    u8* ReceivedData=SERIAL_u8ptrGetReceivingBuffer();
                   Calendar test;
                   memcpy(&test,&ReceivedData[RTC_DATA_INDEX],sizeof(Calendar));
                    RTC_voidSetDateTime(&test);
                    break;
                }

                case METERING_CALIBRATE_MESSAGE:
                    /*!TODO : Analyze the frame with the working voltage and the load connected*/
                    break;

                case IMAGE_TRANSFER_MESSAGE:
                    /*!TODO : to make a transition to the Image Handling state*/
                    break;

            }
            break;

        case EV_WRONG_CRC:
            SERIAL_u8SendFrameAsynch("wrong CRC\r\n");
            break;
        case EV_RECEIVING_TIMEOUT:
            break;

        default :break;

    }
}


/***************************************************************************
 *
 * Function Name :  USB_voidNewFrameReceivedHandler
 * Parameters    :  Received Message ID.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function to be called to handle events related to
 *                  serial: new frame - new frame with wrong CRC-
 *                  receiving timeout.
 *
 ***************************************************************************/
static void USB_voidNewFrameReceivedHandler(u8 Copy_u8Event,u8 Copy_u8Arg)
{
    Event_t FrameEvent;
    switch (Copy_u8Event)
    {
        case SERIAL_NEW_FRAME:
            /*in case of receiving a frame with correct CRC*/
            FrameEvent.Id=EV_NEW_FRAME_RECEIVED;
            FrameEvent.Arg=Copy_u8Arg;
            break;

        case SERIAL_WRONG_CRC:
            /*in case of receiving a frame with wrong CRC*/
            FrameEvent.Id=EV_WRONG_CRC;
            FrameEvent.Arg=Copy_u8Arg;
            break;

        case SERIAL_RECEIVING_TIMEOUT:
            /*in case of timeout during receiving*/
            FrameEvent.Id=EV_RECEIVING_TIMEOUT;
            FrameEvent.Arg=Copy_u8Arg;
            break;

        default :break;
    }
    /*Send the corresponding event to the state machine */
    FSM_voidSendEvent(&USB_Machine, FrameEvent,FSM_ISR_EVENT);
}
/***************************************************************************
 *
 * Function Name :  USB_voidAnalyzeRtcFrame
 * Parameters    :  none.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function to be called to handle RTC Calibration Frame
 *
 ***************************************************************************/
void USB_voidAnalyzeRtcFrame(void)
{

}

