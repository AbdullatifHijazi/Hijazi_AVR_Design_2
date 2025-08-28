/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   19 May 2022                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef HAL_LCD_CONFIG_H_
#define HAL_LCD_CONFIG_H_




/* LCD Pins Configuration */


/*RS */
#define     LCD_PORT_RS         PORT02
#define     LCD_PIN_RS          GPIO_PIN_7
/*EN*/
#define     LCD_PORT_EN         PORT03
#define     LCD_PIN_EN          GPIO_PIN_2
/*D7*/
#define     LCD_PORT_D7         PORT01
#define     LCD_PIN_D7          GPIO_PIN_6
/*D6*/
#define     LCD_PORT_D6         PORT05
#define     LCD_PIN_D6          GPIO_PIN_3
/*D5*/
#define     LCD_PORT_D5         PORT05
#define     LCD_PIN_D5          GPIO_PIN_1
/*D4*/
#define     LCD_PORT_D4         PORT03
#define     LCD_PIN_D4          GPIO_PIN_3
/*LCDPWR*/
#define     LCD_PORT_PWR        PORT05
#define     LCD_PIN_PWR         GPIO_PIN_4



#define  LCD_EN_IO             GPIO_PIN_2
#define  LCD_EN_PORT           GPIO_PORT03
#define  LCD_EN_MODE_LOW       GPIO_MODE_OUT_LOW
#define  LCD_EN_MODE_HIGH      GPIO_MODE_OUT_HIGH

#define  LCD_RS_IO             GPIO_PIN_7
#define  LCD_RS_PORT           GPIO_PORT02
#define  LCD_RS_MODE_LOW       GPIO_MODE_OUT_LOW
#define  LCD_RS_MODE_HIGH      GPIO_MODE_OUT_LOW

#define  LCD_DATA0_IO          GPIO_PIN_3
#define  LCD_DATA0_PORT        GPIO_PORT03
#define  LCD_DATA0_MODE_LOW    GPIO_MODE_OUT_LOW
#define  LCD_DATA0_MODE_HIGH   GPIO_MODE_OUT_HIGH

#define  LCD_DATA1_IO          GPIO_PIN_1
#define  LCD_DATA1_PORT        GPIO_PORT05
#define  LCD_DATA1_MODE_LOW    GPIO_MODE_OUT_LOW
#define  LCD_DATA1_MODE_HIGH   GPIO_MODE_OUT_HIGH

#define  LCD_DATA2_IO          GPIO_PIN_3
#define  LCD_DATA2_PORT        GPIO_PORT05
#define  LCD_DATA2_MODE_LOW    GPIO_MODE_OUT_LOW
#define  LCD_DATA2_MODE_HIGH   GPIO_MODE_OUT_HIGH

#define  LCD_DATA3_IO          GPIO_PIN_6
#define  LCD_DATA3_PORT        GPIO_PORT01
#define  LCD_DATA3_MODE_LOW    GPIO_MODE_OUT_LOW
#define  LCD_DATA3_MODE_HIGH   GPIO_MODE_OUT_HIGH



#endif /* HAL_LCD_CONFIG_H_ */
