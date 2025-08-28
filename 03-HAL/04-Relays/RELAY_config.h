/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   26 Jan 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _HAL_RELAYS_RELAY_CONFIG_H_
#define _HAL_RELAYS_RELAY_CONFIG_H_

#define  RELAY_DISCONNECT 0
#define  RELAY_CONNECT    1

#define  RELAY_PHASE_A_PORT_PIN          GPIO_PORT07  ,  GPIO_PIN_6
#define  RELAY_PHASE_B_PORT_PIN          GPIO_PORT07  ,  GPIO_PIN_7
#define  RELAY_PHASE_C_PORT_PIN          GPIO_PORT08  ,  GPIO_PIN_0

#define  RELAY_1_PORT_PIN                GPIO_PORT08  ,  GPIO_PIN_1
#define  RELAY_2_PORT_PIN                GPIO_PORT08  ,  GPIO_PIN_2
#define  RELAY_3_PORT_PIN                GPIO_PORT08  ,  GPIO_PIN_3
#define  RELAY_4_PORT_PIN                GPIO_PORT08  ,  GPIO_PIN_4


#endif /* 03_HAL_RELAYS_RELAY_CONFIG_H_ */
