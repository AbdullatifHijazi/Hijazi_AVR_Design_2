/*
 * USB_Test.c
 *
 *  Created on: Mar 2, 2023
 *      Author: abdulatif.hegazy
 */
#include <01-APP/10-FSM/FSM_TEST.h>
#include "STD_TYPES.h"
#include <intrinsics.h>
#include <LCD_interface.h>
#include "USB_Test.h"
#include <SERIAL_interface.h>

#include <SWTIMER_interface.h>
#include <USART_interface.h>
#include "UTILES.h"


//void USB_Test (void)
//{
//   switch(TestSSubState)
//  {
//    /**************SSTST_Init*****************/
//  case SSTST_INIT:
//    LCD_voidWriteStringToLCD(Msg_usb_Test);
//    __delay_cycles(T100MS);
//    USB_TestFlag = 1;
//    USB_Testcounter = 0 ;
//    SetCommuncationPath(USB) ; // (RS232_DIRCTION);
//    __delay_cycles(T500MS);
//    USART_voidSendByte (UART0 , 'A');
//    SWTimer_voidStart(&InstTestProcessTimer,10);
//    TestSSubState = SSTST_DUM1 ;
//    break;
//
//    /**************SSTST_DUM1*****************/
//  case SSTST_DUM1:
//      USART_voidSendByte (UART0 , 'A');
//    __delay_cycles(T50MS);
//    if(SWTimer_u8CheckOverflow(&InstTestProcessTimer))
//    {
//      SetErrorBitAddress(ERROR_USB);
//      SetCommuncationPath(DUT_COMM); // Device_Under_Testing
//      OpticalTestFlag = 0;
//      LCD_voidSendByte('\n' , LCD_DATA);
//      GoToNextProcess();
//    }
//    else if (USB_Testcounter > 10)
//    {
//        USB_Testcounter = 0;
//        USB_TestFlag = 0;
//      SetCommuncationPath(DUT_COMM);
//      LCD_voidSendByte('\n' , LCD_DATA);
//      __delay_cycles(T1000MS);
//      GoToNextProcess();
//    }
//    break;
//  }
//}
