/*
 * LED_TEST.c
 *
 *  Created on: Feb 12, 2023
 *      Author: abdulatif.hegazy
 */

#include <LCD_interface.h>
#include <LED_interface.h>
#include <../../../03-HAL/06-Switches/Switches_interface.h>
#include <../../../02-SERVICES/SWT/SWTIMER_interface.h>
#include <01-APP/12-VisualTests/02-LED_Test/LED_TEST.h>
#include "UTILES.h"
const char Message[]   = "LED_Test ";

void LED_TEST_void (void)
{
   if(CheckPassSwitch())
   {
//       LCD_voidClear();
       LCD_voidWriteStringToLCD("Pass_LED\n");
//       SWTimer_voidStart(&InstTestProcessTimer, 1000000000000);
       _delay_ms(100);
       LED_voidTurnOnPass();
//       SWTimer_voidStop(&InstTestProcessTimer);
   }
   else if (CheckFailSwitch())
   {
//        LCD_voidClear();
        LCD_voidWriteStringToLCD("Fail_LED\n");
//        SWTimer_voidStart(&InstTestProcessTimer, 100000000000);
        _delay_ms(100);
        LED_voidTurnOnFail();
//        SWTimer_voidStop(&InstTestProcessTimer);
   }
   else
   {
       SWTimer_voidStop(&InstTestProcessTimer);
    LCD_voidWriteStringToLCD(Message);
    LED_voidTurnOffPass();
    LED_voidTurnOffFail();
   }
}

