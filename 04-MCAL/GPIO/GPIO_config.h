/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   21 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef MCAL_DIO_GPIO_CONFIG_H_
#define MCAL_DIO_GPIO_CONFIG_H_


/* Initial Mode passed to function GPIO_voidInitAllPins()
 * to initiate all pins at the start of the code */

/* Options :
 *
 GPIO_MODE_IN_FL_NO_IT                  Input mode, Floating, No Interrpts
 GPIO_MODE_IN_PU_NO_IT                  Input mode, Pull-up, No Interrpts
 GPIO_MODE_IN_PD_NO_IT                  Input mode, Pull-down, No Interrpts
 GPIO_MODE_IN_FL_IT_HL                  Input mode, Floating, Interrupt(High to Low edge)
 GPIO_MODE_IN_FL_IT_LH                  Input mode, Floating, Interrupt(Low to High edge)
 GPIO_MODE_IN_PU_IT_HL                  Input mode, Pull-up, Interrupt(High to Low edge)
 GPIO_MODE_IN_PU_IT_LH                  Input mode, Pull-up, Interrupt(Low to High edge)
 GPIO_MODE_IN_PD_IT_HL                  Input mode, Pull-down, Interrupt(High to Low edge)
 GPIO_MODE_IN_PD_IT_LH                  Input mode, Pull-down, Interrupt(Low to High edge)
 GPIO_MODE_OUT_LOW                      Output mode, Low initial value
 GPIO_MODE_OUT_HIGH                     Output mode, High initial value
 GPIO_MODE_PER_IN                       Peripheral mode, Input
 GPIO_MODE_PER_OUT                      Peripheral mode, Output


 */

/***************************************************************************/
/*                          PORT01                                         */
/***************************************************************************/

#define         GPIO_PORT01_PIN_0_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT01_PIN_1_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT01_PIN_2_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT01_PIN_3_MODE              GPIO_MODE_IN_FL_NO_IT           /*  External battery ADC Channel    */
#define         GPIO_PORT01_PIN_4_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT01_PIN_5_MODE              GPIO_MODE_IN_FL_NO_IT           /*  L-ion Battery ADC   */
#define         GPIO_PORT01_PIN_6_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT01_PIN_7_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */

/***************************************************************************/

/***************************************************************************/
/*                          PORT02                                         */
/***************************************************************************/

#define         GPIO_PORT02_PIN_0_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT02_PIN_1_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT02_PIN_2_MODE              GPIO_MODE_IN_FL_IT_HL           /*  Switch 1 input with interrupt high to low   */
#define         GPIO_PORT02_PIN_3_MODE              GPIO_MODE_IN_FL_IT_HL           /*  Switch 2 input with interrupt high to low   */
#define         GPIO_PORT02_PIN_4_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT02_PIN_5_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT02_PIN_6_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT02_PIN_7_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */

/***************************************************************************/

/***************************************************************************/
/*                          PORT03                                         */
/***************************************************************************/

#define         GPIO_PORT03_PIN_0_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT03_PIN_1_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT03_PIN_2_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT03_PIN_3_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT03_PIN_4_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT03_PIN_5_MODE              GPIO_MODE_OUT_LOW               /*  No Connection  */
#define         GPIO_PORT03_PIN_6_MODE              /*GPIO_MODE_PER_IN*/GPIO_MODE_OUT_LOW               /*  LCD Enable Pin */
#define         GPIO_PORT03_PIN_7_MODE              /*GPIO_MODE_PER_OUT*/GPIO_MODE_OUT_LOW               /*  LCD Read/Write Pin*/

/***************************************************************************/

/***************************************************************************/
/*                          PORT04                                         */
/***************************************************************************/

#define         GPIO_PORT04_PIN_0_MODE              /*GPIO_MODE_PER_OUT*/GPIO_MODE_OUT_HIGH              /*  LCD Power Pin   */
#define         GPIO_PORT04_PIN_1_MODE              GPIO_MODE_PER_IN                /*  USB RX  */
#define         GPIO_PORT04_PIN_2_MODE              GPIO_MODE_PER_OUT               /*  USB TX  */
#define         GPIO_PORT04_PIN_3_MODE              GPIO_MODE_OUT_HIGH              /*  SD Card Chip Select Pin */
#define         GPIO_PORT04_PIN_4_MODE              GPIO_MODE_PER_IN                /*  SD Card MOSI    */
#define         GPIO_PORT04_PIN_5_MODE              GPIO_MODE_PER_OUT               /*  SD Card MISO    */
#define         GPIO_PORT04_PIN_6_MODE              GPIO_MODE_PER_OUT               /*  SD Card Clock   */
#define         GPIO_PORT04_PIN_7_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */

/***************************************************************************/

/***************************************************************************/
/*                          PORT05                                         */
/***************************************************************************/

#define         GPIO_PORT05_PIN_0_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */
#define         GPIO_PORT05_PIN_1_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */
#define         GPIO_PORT05_PIN_2_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */
#define         GPIO_PORT05_PIN_3_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */
#define         GPIO_PORT05_PIN_4_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */
#define         GPIO_PORT05_PIN_5_MODE              GPIO_MODE_OUT_LOW               /*  LCD D7 Pin  */
#define         GPIO_PORT05_PIN_6_MODE              GPIO_MODE_OUT_LOW               /*  LCD D6 Pin  */
#define         GPIO_PORT05_PIN_7_MODE              GPIO_MODE_OUT_LOW               /*  LCD D5 Pin  */

/***************************************************************************/

/***************************************************************************/
/*                          PORT06                                         */
/***************************************************************************/

#define         GPIO_PORT06_PIN_0_MODE              GPIO_MODE_OUT_LOW               /*  LCD D4 Pin  */
#define         GPIO_PORT06_PIN_1_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */
#define         GPIO_PORT06_PIN_2_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */
#define         GPIO_PORT06_PIN_3_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */
#define         GPIO_PORT06_PIN_4_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */
#define         GPIO_PORT06_PIN_5_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */
#define         GPIO_PORT06_PIN_6_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */
#define         GPIO_PORT06_PIN_7_MODE              GPIO_MODE_OUT_LOW               /*  No Connection   */

/***************************************************************************/

/***************************************************************************/
/*                          PORT07                                         */
/***************************************************************************/

#define         GPIO_PORT07_PIN_0_MODE              GPIO_MODE_OUT_LOW                /*  No Connection   */
#define         GPIO_PORT07_PIN_1_MODE              GPIO_MODE_OUT_LOW                /*  No Connection   */
#define         GPIO_PORT07_PIN_2_MODE              GPIO_MODE_OUT_LOW                /*  No Connection   */
#define         GPIO_PORT07_PIN_3_MODE              GPIO_MODE_OUT_LOW                /*  No Connection   */
#define         GPIO_PORT07_PIN_4_MODE              GPIO_MODE_OUT_LOW                /*  No Connection   */
#define         GPIO_PORT07_PIN_5_MODE              GPIO_MODE_OUT_LOW                /*  No Connection   */
#define         GPIO_PORT07_PIN_6_MODE              GPIO_MODE_OUT_LOW                /*  No Connection   */
#define         GPIO_PORT07_PIN_7_MODE              GPIO_MODE_OUT_LOW                /*  No Connection   */

/***************************************************************************/

/***************************************************************************/
/*                          PORT08                                         */
/***************************************************************************/

#define         GPIO_PORT08_PIN_0_MODE              GPIO_MODE_OUT_LOW                 /*  No Connection  */
#define         GPIO_PORT08_PIN_1_MODE              GPIO_MODE_OUT_LOW                 /*  No Connection   */
#define         GPIO_PORT08_PIN_2_MODE              GPIO_MODE_OUT_LOW                 /*  No Connection   */
#define         GPIO_PORT08_PIN_3_MODE              GPIO_MODE_OUT_LOW                 /*  No Connection   */
#define         GPIO_PORT08_PIN_4_MODE              GPIO_MODE_OUT_LOW                 /*  Buzzer    */
#define         GPIO_PORT08_PIN_5_MODE              GPIO_MODE_OUT_LOW                 /*  No Connection   */
#define         GPIO_PORT08_PIN_6_MODE              GPIO_MODE_OUT_LOW                 /*  No Connection   */
#define         GPIO_PORT08_PIN_7_MODE              GPIO_MODE_OUT_LOW                 /*  No Connection   */

/***************************************************************************/

/***************************************************************************/
/*                          PORT09                                         */
/***************************************************************************/

#define         GPIO_PORT09_PIN_0_MODE              GPIO_MODE_OUT_LOW                  /*  No Connection   */
#define         GPIO_PORT09_PIN_1_MODE              GPIO_MODE_OUT_LOW                  /*  No Connection   */
#define         GPIO_PORT09_PIN_2_MODE              GPIO_MODE_OUT_LOW                  /*  No Connection   */
#define         GPIO_PORT09_PIN_3_MODE              GPIO_MODE_OUT_LOW                  /*  No Connection   */
#define         GPIO_PORT09_PIN_4_MODE              GPIO_MODE_OUT_LOW                  /*  No Connection   */
#define         GPIO_PORT09_PIN_5_MODE              GPIO_MODE_OUT_LOW                  /*  No Connection   */
#define         GPIO_PORT09_PIN_6_MODE              GPIO_MODE_OUT_LOW                  /*  No Connection   */
#define         GPIO_PORT09_PIN_7_MODE              GPIO_MODE_OUT_LOW                  /*  No Connection   */

/***************************************************************************/

/***************************************************************************/
/*                          PORT10                                         */
/***************************************************************************/

#define         GPIO_PORT10_PIN_0_MODE              GPIO_MODE_OUT_LOW                   /*  Led0   */
#define         GPIO_PORT10_PIN_1_MODE              GPIO_MODE_OUT_LOW                   /*  Led1   */
#define         GPIO_PORT10_PIN_2_MODE              GPIO_MODE_OUT_LOW                   /*  Led2   */
#define         GPIO_PORT10_PIN_3_MODE              GPIO_MODE_OUT_LOW                   /*  Led3   */
#define         GPIO_PORT10_PIN_4_MODE              GPIO_MODE_OUT_LOW                   /*  Led4   */
#define         GPIO_PORT10_PIN_5_MODE              GPIO_MODE_OUT_LOW                   /*  Led5   */
#define         GPIO_PORT10_PIN_6_MODE              GPIO_MODE_OUT_LOW                   /*  Led6   */
#define         GPIO_PORT10_PIN_7_MODE              GPIO_MODE_OUT_LOW                   /*  No Connection   */

/***************************************************************************/

/***************************************************************************/
/*                          PORT11                                         */
/***************************************************************************/

#define         GPIO_PORT11_PIN_0_MODE              GPIO_MODE_OUT_LOW
#define         GPIO_PORT11_PIN_1_MODE              GPIO_MODE_OUT_LOW
#define         GPIO_PORT11_PIN_2_MODE              GPIO_MODE_OUT_LOW
#define         GPIO_PORT11_PIN_3_MODE              GPIO_MODE_OUT_LOW
#define         GPIO_PORT11_PIN_4_MODE              GPIO_MODE_OUT_LOW
#define         GPIO_PORT11_PIN_5_MODE              GPIO_MODE_OUT_LOW
#define         GPIO_PORT11_PIN_6_MODE              GPIO_MODE_OUT_LOW
#define         GPIO_PORT11_PIN_7_MODE              GPIO_MODE_OUT_LOW

/***************************************************************************/



#endif /* MCAL_DIO_GPIO_CONFIG_H_ */
