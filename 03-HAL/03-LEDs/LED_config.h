/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   08 June 2022                                              */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _HAL_LEDS_LED_CONFIG_H_
#define _HAL_LEDS_LED_CONFIG_H_


/*
 * add led ports and pin in pair
 *
 * */

#define         HIGH                                1

#define         PASS_LED_PORT_PIN                   GPIO_PORT02 , GPIO_PIN_5
#define         FAIL_LED_PORT_PIN                   GPIO_PORT02 , GPIO_PIN_6

#define         PASS_LED_PORT_PIN_ON                GPIO_PORT02 , GPIO_PIN_5 , HIGH
#define         PASS_LED_PORT_PIN_OFF               GPIO_PORT02 , GPIO_PIN_5
#define         FAIL_LED_PORT_PIN_ON                GPIO_PORT02 , GPIO_PIN_6 , HIGH
#define         FAIL_LED_PORT_PIN_OFF               GPIO_PORT02 , GPIO_PIN_6

#endif /* 03_HAL_LEDS_LED_CONFIG_H_ */
