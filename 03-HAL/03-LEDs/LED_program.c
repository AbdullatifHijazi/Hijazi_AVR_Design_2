/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   08 June 2022                                              */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/*  Including Libraries */
#include <STD_TYPES.h>
#include <03-HAL/01-Buzzer/BUZZER_interface.h>
#include <03-HAL/03-LEDs/LED_config.h>
#include <03-HAL/03-LEDs/LED_interface.h>
#include <03-HAL/03-LEDs/LED_private.h>
#include <../../04-MCAL/GPIO/GPIO_interface.h>
#include <BIT_MATH.h>

#include <UTILES.h>
#include <msp430.h>


/*  Include lower drivers*/

__inline void LED_voidTurnOnPass (void)
{
   GPIO_voidSetPin(PASS_LED_PORT_PIN);// BUZZER_voidToggle();
}
__inline void LED_voidTurnOffPass(void)
{
    GPIO_voidClearPin(PASS_LED_PORT_PIN);_delay_ms(100);
}
/////////////////////////////////////////////////////////

__inline void LED_voidTurnOnFail (void)
{
    GPIO_voidSetPin(FAIL_LED_PORT_PIN); //BUZZER_voidToggle();
}
__inline void LED_voidTurnOffFail(void)
{
    GPIO_voidClearPin(FAIL_LED_PORT_PIN);_delay_ms(100);
}
//////////////////////////////////////////////////////////
__inline void LED_voidTogglePass (void)
{
    GPIO_voidTogglePin(PASS_LED_PORT_PIN);
}
__inline void LED_voidToggleFail (void)
{
    GPIO_voidTogglePin(FAIL_LED_PORT_PIN);
}
