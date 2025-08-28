/*
 * RS_485_Test.c
 *
 *  Created on: Feb 20, 2023
 *      Author: abdulatif.hegazy
 */
#include <01-APP/10-FSM/FSM_TEST.h>
#include <STD_TYPES.h>
#include "RS_485_Test.h"
#include <intrinsics.h>
#include <LCD_interface.h>
#include <SERIAL_interface.h>

#include <SWTIMER_interface.h>
#include <USART_interface.h>
#include "UTILES.h"

void ProcessRs485Test(void)
{
  switch(TestSubState)
  {

  case STST_INIT:
      LCD_voidWriteStringToLCD(MsgRs485Test);
    SetCommuncationPath(RS485_DIRCTION);
    __delay_cycles(T100MS);
    Rs1TestFlag = 1;
    USART_voidSendByte (UART3 , 'C');
    SWTimer_voidStart(&InstTestProcessTimer,10);
    TestSubState = STST_DUM1;
    break;

  case STST_DUM1:
      USART_voidSendByte (UART3 , 'C');
    __delay_cycles(T100MS);
    if (SWTimer_u8CheckOverflow(&InstTestProcessTimer))
    {
      SetErrorBitAddress(ERROR_RS485_RECEIVER);
      RS485Testcounter=0;
      SetCommuncationPath(DUT_COMM);
      Rs1TestFlag = 0;
      __delay_cycles(T100MS);
      GoToNextProcess();
    }
    else if (RS485Testcounter > 10)
    {
      RS485Testcounter=0;
      Rs1TestFlag = 0;
      SetCommuncationPath(DUT_COMM);
      __delay_cycles(T100MS);
      GoToNextProcess();
    }
    break;

  }
}
