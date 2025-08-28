/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   08 June 2022                                              */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/*Include libraries*/
#include  "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include  "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include  "../../00-LIB/Uitles/UTILES.h"

#include <msp430.h>


/*  Include lower drivers*/
#include <GPIO_interface.h>


/*  Include own driver headers*/
#include <LED_config.h>
#include <LED_interface.h>
#include <LED_private.h>


__inline void LED_voidTurnOnPass (void)
{
   GPIO_voidSetPin(PASS_LED_PORT_PIN);
}
__inline void LED_voidTurnOffPass(void)
{
    GPIO_voidClearPin(PASS_LED_PORT_PIN);
}
__inline void LED_voidTogglePass (void)
{
    GPIO_voidTogglePin(PASS_LED_PORT_PIN);
}

__inline void LED_voidTurnOnFail (void)
{
    GPIO_voidSetPin(FAIL_LED_PORT_PIN);
}
__inline void LED_voidTurnOffFail(void)
{
    GPIO_voidClearPin(FAIL_LED_PORT_PIN);
}
__inline void LED_voidToggleFail (void)
{
    GPIO_voidTogglePin(FAIL_LED_PORT_PIN);
}
