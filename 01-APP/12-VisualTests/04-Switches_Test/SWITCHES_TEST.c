/*
 * SWITCHES_TEST.c
 *
 *  Created on: Feb 12, 2023
 *      Author: abdulatif.hegazy
 */
#include <01-APP/10-FSM/FSM_TEST.h>
#include <01-APP/12-VisualTests/04-Switches_Test/SWITCHES_TEST.h>
#include <STD_TYPES.h>
#include <intrinsics.h>
#include <LCD_interface.h>

#include "../06-Switches/Switches_private.h"


//extern unsigned char TestSubState;

void ProcessSwitchsTest(void)
{
   switch(TestSubState)
   {
    case STST_INIT: /* If Switches is Shorted Circuit */
       LCD_voidWriteStringToLCD(MsgSwitches);
       if( CheckPassSwitch() )
           SetErrorBitAddress(ERROR_PASS_SWITCH);
       if( CheckFailSwitch() )
         SetErrorBitAddress(ERROR_FAIL_SWITCH);
       __delay_cycles(T1000MS);
       TestSubState = STST_DUM1;

   case STST_DUM1:
       LCD_voidWriteStringToLCD(MsgPassSwitch);
       SWTimer_voidStart(&InstTestProcessTimer,30);
       TestSubState = STST_DUM2;
       break;

   case STST_DUM2:
       if( CheckPassSwitch())
       {
          LCD_voidWriteStringToLCD("Pass Switch\n");
          SWTimer_voidStop(&InstTestProcessTimer);
          TestSubState = STST_DUM3;
       }
       else if(SWTimer_u8CheckOverflow(&InstTestProcessTimer))
       {
           SWTimer_voidStop(&InstTestProcessTimer);
           SetErrorBitAddress(ERROR_PASS_SWITCH);
           TestSubState = STST_DUM3;
       }
       break;

   case STST_DUM3:
     LCD_voidWriteStringToLCD(MsgFailSwitch);
     SWTimer_voidStart(&InstTestProcessTimer,30);
     TestSubState = STST_DUM4;
       break;

   case STST_DUM4:
      if( CheckFailSwitch())
       {
          SWTimer_voidStop(&InstTestProcessTimer);
          LCD_voidWriteStringToLCD("Fail Switch\n");
          GoToNextProcess();
       }
       else if(SWTimer_u8CheckOverflow(&InstTestProcessTimer))
       {
           SWTimer_voidStop(&InstTestProcessTimer);
           SetErrorBitAddress(ERROR_FAIL_SWITCH);
           GoToNextProcess();
       }

       break;

   }
}
