/*
 * Switches_program.c
 *
 *  Created on: Feb 1, 2023
 *      Author: abdulatif.hegazy
 */

/*Include libraries*/
#include <STD_TYPES.h>
#include <GPIO_interface.h>

#include "Switches_config.h"
#include "Switches_interface.h"
#include "Switches_private.h"

#include "msp430.h"

unsigned char KeyPress = 0;

unsigned char CheckPassSwitch(void)
{
    if(GPIO_u8ReadPin( PASS_KEY_PORT , PASS_KEY_PIN ))
        return 0;
    else
    {
        KeyPress = 1;
        return 1;
    }
}
/******************************************************************************/
unsigned char CheckFailSwitch(void)
{

        if(GPIO_u8ReadPin( FAIL_KEY_PORT , FAIL_KEY_PIN))
        return 0;
    else
    {
        KeyPress = 1;
        return 1;
    }
}
