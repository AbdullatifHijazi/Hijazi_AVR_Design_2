/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   09 June 2022                                              */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/* */
#include <03-HAL/01-Buzzer/BUZZER_config.h>
#include <03-HAL/01-Buzzer/BUZZER_interface.h>
#include <03-HAL/01-Buzzer/BUZZER_private.h>
#include "../../04-MCAL/GPIO/GPIO_interface.h"
#include "../../04-MCAL/TIMER_A/TIMERA_interface.h"
#include    <STD_TYPES.h>
#include    <BIT_MATH.h>
#include    <UTILES.h>
#include    <msp430.h>



__inline void BUZZER_voidTurnOn(void)
{
    GPIO_voidSetPin(BUZZER_PORT_PIN);
}

__inline void BUZZER_voidTurnOff(void)
{
    GPIO_voidClearPin(BUZZER_PORT_PIN);
}
__inline void BUZZER_voidToggle(void)
{
    BUZZER_voidTurnOn();
    _delay_ms(100);
    BUZZER_voidTurnOff();
}



