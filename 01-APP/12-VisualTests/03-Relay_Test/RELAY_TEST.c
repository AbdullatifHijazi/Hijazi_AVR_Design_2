/*
 * RELAY_TEST.c
 *
 *  Created on: Feb 12, 2023
 *      Author: abdulatif.hegazy
 */
#include <STD_TYPES.h>
#include <intrinsics.h>
#include <../../../03-HAL/02-LCD/LCD_interface.h>
#include <../../../03-HAL/04-Relays/RELAY_config.h>
#include <../../../03-HAL/04-Relays/RELAY_interface.h>
#include <../../../03-HAL/06-Switches/Switches_interface.h>
#include <01-APP/10-FSM/FSM_TEST.h>
#include <01-APP/12-VisualTests/03-Relay_Test/RELAY_TEST.h>
#include <UTILES.h>

//extern unsigned char TestSubState;

const char RelayTestMsg[]=  "Testing Relay...";
const char MsgRelay[] =  "Relays Test.. ";

void RELAY_SELF_TEST_void(void)
{
  RELAY_1_OPEN();_delay_ms(100);RELAY_1_CLOSE();_delay_ms(100);
  RELAY_2_OPEN();_delay_ms(100);RELAY_2_CLOSE();_delay_ms(100);
  RELAY_3_OPEN();_delay_ms(100);RELAY_3_CLOSE();_delay_ms(100);
  RELAY_4_OPEN();_delay_ms(100);RELAY_4_CLOSE();_delay_ms(100);


  RELAY_PHASE_A_OPEN();_delay_ms(100);RELAY_PHASE_A_CLOSE();_delay_ms(100);
  RELAY_PHASE_B_OPEN();_delay_ms(100);RELAY_PHASE_B_CLOSE();_delay_ms(100);
  RELAY_PHASE_C_OPEN();_delay_ms(100);RELAY_PHASE_C_CLOSE();_delay_ms(100);

}

void ProcessRelayTest(void)
{
  static char CurrentRelay = 0 ;
  switch(TestSubState)
  {
     case STST_INIT:
       LCD_voidWriteStringToLCD(MsgRelay);
       __delay_cycles(T1000MS);
       LCD_voidWriteStringToLCD("Relay \nPass or Fail ?");
       TestSubState = STST_DUM1;
       break;

     case STST_DUM1:
       if(CurrentRelay > RELAY_4 )
         GoToNextProcess();
       else
       {
         LCD_voidGotoXY(7,0);
         LCD_voidSendByte('1'+CurrentRelay , LCD_DATA);
         RELAY_voidSetStatus(CurrentRelay,RELAY_CONNECT);
         __delay_cycles(T1000MS);
         RELAY_voidSetStatus(CurrentRelay,RELAY_DISCONNECT);
         TestSubState = STST_DUM2;
       }
       break;

    case STST_DUM2:
      if(CheckPassSwitch())
      {
        CurrentRelay++;
        TestSubState = STST_DUM1;
        __delay_cycles(T1000MS);
      }
      else if (CheckFailSwitch())
      {
        SetErrorBitAddress(ERROR_RELAY_1+CurrentRelay);
        CurrentRelay++;
        TestSubState = STST_DUM1;
        __delay_cycles(T1000MS);
      }
      break;
  }

}
