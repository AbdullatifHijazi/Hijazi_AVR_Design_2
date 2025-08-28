/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   12 July 2022                                              */
/*  Version  :   V1.0                                                      */
/***************************************************************************/


/*Including Libraries*/
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include    <msp430.h>

/*Including Lower Layers APIs*/
#include    "../../04-MCAL/FlashCTL/FlashCTL_interface.h"
#include    "../../04-MCAL/USART/USART_interface.h"
#include    "../../04-MCAL/INTERRUPT/INTERRUPT_interface.h"
#include    "../../03-HAL/LCD/LCD_interface.h"

/*Including own API header files*/
#include    "BSL_interface.h"
#include    "BSL_private.h"
#include    "BSL_config.h"


void BSL_voidInit(void)
{
    INTERRUPT_voidSetUSART3Receive(voidUartHandler);
    USART_voidEnableInterrupt(UART3, USART_RECEIVE_INTERRUPT_ENABLE);
    Image_Status = IMAGE_IS_NOT_READY ;
    Flash_ptr = BSL_IMAGE_ADDRESS;
    BSL_Frame_Index = 0 ;
}

u8   u8ValidateFrame(u8* Copy_PtrFrame , u8 Copy_u8Length)
{
    u8 Local_u8Counter,Local_u8Return=0 , Local_u8CRC = 0 ;
    for (Local_u8Counter = 1 ; Local_u8Counter < Copy_u8Length ; Local_u8Counter++ )
    {
        Local_u8CRC += Copy_PtrFrame[Local_u8Counter];
    }
    Local_u8CRC = (~(Local_u8CRC & 0xFF) + 1 ) ;
    if(Local_u8CRC == Copy_PtrFrame[Local_u8Counter])
        Local_u8Return = 1 ;
    return Local_u8Return;

}
void voidUartHandler(u8 Copy_u8ReceivedChar)
{
    switch (Image_Status)
    {
        case IMAGE_IS_NOT_READY:
            /*check for password if ok erase the image section in the flash and go to the next case in the next time  */
            if(BSL_Password[BSL_Frame_Index] == Copy_u8ReceivedChar)
            {
//                SCHEDULER_voidStop() ;
                TA0CCTL0=   0x00 ;
                P2IE    =   0x00 ;
                DMA0CTL =   0x00 ;
                DMA1CTL =   0x00 ;
                BSL_Frame_Index++;
                if( BSL_Frame_Index == PASSWORD_LENGTH)
                {
                    LCD_voidWriteStringToLCD("  Receiving...  \n                ");
                    FlashCtl_eraseBank(FLASH_BANK_3);
                    Image_Status = IMAGE_IS_PROCESSING ;
                    BSL_Frame_Index = 0 ;
                    USART_voidSendByte( UART3 , 'o' ) ;
                    USART_voidSendByte( UART3 , 'k' ) ;
                }
            }
            else
            {
                BSL_Frame_Index = 0 ;

            }

            break;

        case IMAGE_IS_PROCESSING:

            if(Copy_u8ReceivedChar != NEW_LINE_TERMINATION )                         /*searching for the end of the line sent from the sender tool */
            {
                BSL_Frame[BSL_Frame_Index] = Copy_u8ReceivedChar ;    /* if it's not the end save the char to the array */
                BSL_Frame_Index++ ;                                   /* and increase the index of array for the next element */
            }
            else
            {
                u8 Local_u8Counter;
                for(Local_u8Counter = 1 ; Local_u8Counter < BSL_Frame_Index ; )
                {
                    if(BSL_Frame[Local_u8Counter] <= '9')
                        BSL_Frame[Local_u8Counter]-='0';
                    else
                        BSL_Frame[Local_u8Counter]=BSL_Frame[Local_u8Counter] - 'A' + 10 ;

                    if(BSL_Frame[Local_u8Counter+1] <= '9')
                        BSL_Frame[Local_u8Counter+1]-= '0';
                    else
                        BSL_Frame[Local_u8Counter+1] = BSL_Frame[Local_u8Counter+1] - 'A' + 10 ;

                    BSL_Frame[(Local_u8Counter/2) +1] = (BSL_Frame[Local_u8Counter]<<4 ) + BSL_Frame[Local_u8Counter+1];
                    Local_u8Counter = Local_u8Counter+2;
                }

                FlashCtl_write8( BSL_Frame , Flash_ptr , ( BSL_Frame_Index / 2 ) );
                Flash_ptr = Flash_ptr + ( BSL_Frame_Index / 2 ) ;
                Image_Length += BSL_Frame_Index / 2 ;
                BSL_Frame_Index = 0 ;
                USART_voidSendByte( UART3 , 'o' ) ;
                USART_voidSendByte( UART3 , 'k' ) ;
                if( BSL_Frame[RECORD_TYPE_INDEX] == INTEL_HEX_END_RECORD )
                {
                    Image_Status = IMAGE_IS_READY ;
                    FlashCtl_eraseSegment(FLASH_INFO_D);
                    FlashCtl_write16((u16*) &Image_Length ,(u16*) FLASH_INFO_D , 1);
                    LCD_voidWriteStringToLCD("   Booting...   \n                ");
                    ( ( void (*)() ) BSL_ADDRESS ) () ; /* Go to the BSL */
                }

            }
            break;

    }


}















//switch(BSL_Frame[HexFileIndex].Frame_Status)
//{
//    case BSL_FRAME_START:
//        if(Copy_u8ReceivedChar == ':')
//        {
//            BSL_Frame[HexFileIndex].HEX_Frame[0]=':';
//            BSL_Frame[HexFileIndex].FrameIndex++ ;
//            BSL_Frame[HexFileIndex].Frame_Status = BSL_UPPER_DIGIT ;
//        }
//        break;
//
//    case BSL_UPPER_DIGIT:
//        if(Copy_u8ReceivedChar <= '9')
//            UPPER_DIGIT = Copy_u8ReceivedChar -'0';
//        else
//            UPPER_DIGIT = Copy_u8ReceivedChar - 'A' + 10 ;
//        BSL_Frame[HexFileIndex].Frame_Status = BSL_LOWER_DIGIT ;
//        break;
//
//    case BSL_LOWER_DIGIT:
//        if(Copy_u8ReceivedChar <= '9')
//            Copy_u8ReceivedChar -= '0';
//        else
//            Copy_u8ReceivedChar =Copy_u8ReceivedChar -'A'+ 10 ;
//        BSL_Frame[HexFileIndex].HEX_Frame[BSL_Frame[HexFileIndex].FrameIndex] = UPPER_DIGIT<<4 + Copy_u8ReceivedChar ;
//        BSL_Frame[HexFileIndex].FrameIndex++ ;
//        if(BSL_Frame[HexFileIndex].FrameIndex == BSL_Frame[HexFileIndex].HEX_Frame[1]+6)
//            BSL_Frame[HexFileIndex].Frame_Status = BSL_FRAME_END ;
//        else
//            BSL_Frame[HexFileIndex].Frame_Status = BSL_UPPER_DIGIT ;
//        break;
//
//    case BSL_FRAME_END:
//        if(BSL_Frame[HexFileIndex].HEX_Frame[4] != 0x01 ) /* End of Intel Hex file */
//        {
//            Image_Length += BSL_Frame[HexFileIndex].FrameIndex - 1;
//            HexFileIndex++;
//            /*write the frame into flash*/
//        }
//        else
//        {
//            Image_IsReady = 1 ;
//            /*write the image length to the info segment*/
//            /* Jump To BSL Address*/
//            /* (void(*)())BSL_Address();*/
//        }
//        /*Send OK */
//
//        break;
