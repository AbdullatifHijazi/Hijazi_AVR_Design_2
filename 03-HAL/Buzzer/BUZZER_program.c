/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   09 June 2022                                              */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/* */
#include    <STD_TYPES.h>
#include    <BIT_MATH.h>
#include    <UTILES.h>
#include    <msp430.h>

#include    <GPIO_interface.h>
#include    <TIMERA_interface.h>

#include    <BUZZER_interface.h>
#include    <BUZZER_private.h>
#include    <BUZZER_config.h>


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
    GPIO_voidTogglePin(BUZZER_PORT_PIN);
}



