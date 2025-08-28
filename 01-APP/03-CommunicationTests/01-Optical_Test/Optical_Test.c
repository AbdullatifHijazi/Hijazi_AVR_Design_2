/*
 * Optical_Test.c
 *
 *  Created on: Feb 20, 2023
 *      Author: abdulatif.hegazy
 */
#include <STD_TYPES.h>
#include <intrinsics.h>
#include <../../03-HAL/02-LCD/LCD_interface.h>
#include <01-APP/10-FSM/FSM_TEST.h>
#include "Optical_Test.h"
#include <SERIAL_interface.h>

#include <SWTIMER_interface.h>
#include <USART_interface.h>
#include "UTILES.h"
void OpticalTest (void)
{
   switch(TestSSubState)
  {
    /**************SSTST_Init*****************/
  case SSTST_INIT:
      LCD_voidWriteStringToLCD(MsgOpticalTest);
      LCD_voidWriteStringToLCD("Optical Test \n");
    __delay_cycles(T100MS);
    OpticalTestFlag = 1;
    OpticalTestcounter = 0 ;
    SetCommuncationPath(OPTICAL_DIRCTION) ; // (RS232_DIRCTION);
    __delay_cycles(T100MS);
    USART_voidSendByte (UART1 , 'A');
    SWTimer_voidStart(&InstTestProcessTimer,10);
    TestSSubState = SSTST_DUM1 ;
    break;

    /**************SSTST_DUM1*****************/
  case SSTST_DUM1:
      USART_voidSendByte (UART1 , 'A');
    __delay_cycles(T50MS);
    if(SWTimer_u8CheckOverflow(&InstTestProcessTimer))
    {
      SetErrorBitAddress(ERROR_OPTICAL);
      SetCommuncationPath(DUT_COMM); // Device_Under_Testing
      OpticalTestFlag = 0;
      LCD_voidSendByte('\n' , LCD_DATA);
      GoToNextProcess();
    }
    else if (OpticalTestcounter > 10)
    {
      OpticalTestcounter = 0;
      OpticalTestFlag = 0;
      SetCommuncationPath(DUT_COMM);
      LCD_voidSendByte('\n' , LCD_DATA);
      __delay_cycles(T1000MS);
      GoToNextProcess();
    }
    break;
  }
}
