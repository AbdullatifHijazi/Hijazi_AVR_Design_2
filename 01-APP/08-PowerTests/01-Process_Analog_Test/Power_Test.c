/*
 * Power_Test.c
 *
 *  Created on: Feb 7, 2023
 *      Author: abdulatif.hegazy
 */

/*Include libraries*/
#include <01-APP/08-PowerTests/01-Process_Analog_Test/Power_Test.h>
#include <01-APP/10-FSM/FSM_TEST.h>
#include "STD_TYPES.h"
#include <ADC10_interface.h>
#include <LCD_interface.h>

const char MsgAnalog[] = "Analog Test 5V";
const char Voltage[] = "V";
const char Eq[] = "=";
const char NewLine[] = "\n";

void ProcessAnalogTest(void)
{
    char ChIndex = 0;
    int Reading = 0 ;
    /* Write on MsgAnalog LCD */
    LCD_voidWriteStringToLCD(MsgAnalog);

    for(ChIndex = 0 ; ChIndex < 6 ;   ChIndex++ )
    {
        /* Reading AnalogVoltage from ChIndex and display it on LCD */
        Reading = ADC10_u16ReadAnalogeVoltage(ChIndex);

        LCD_voidWriteStringToLCD(Voltage);

        LCD_voidWriteStringToLCD(Eq);
        SendVoltagToLCD(Reading);

        LCD_voidWriteStringToLCD(NewLine);
        if( Reading >  550 || Reading <  450 )
        {
          SetErrorBitAddress(ChIndex);
        }
    }
//    GoToNextProcess();
}
