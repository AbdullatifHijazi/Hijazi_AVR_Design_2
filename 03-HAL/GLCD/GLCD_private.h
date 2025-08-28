/*
 * GLCD_private.h
 *
 *  Created on: ??þ/??þ/????
 *      Author: ahmed.elsayed
 */

#ifndef _HAL_GLCD_GLCD_PRIVATE_H_
#define _HAL_GLCD_GLCD_PRIVATE_H_

/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   19 May 2022                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef HAL_LCD_PRIVATE_H_
#define HAL_LCD_PRIVATE_H_
/*
 * LCD Pins:
 * R/W --> HIGH: Read from LCD                      LOW: writing to LCD
 * RS  --> HIGH: writing data                       LOW: writing command
 * EN  --> HIGH: enabling communication with LCD    LOW: Disabling communication with LCD
 *
 *
 * 4 Bit mode:
 * Using pins from D4~D7 writing the highest 4 bit of the data then the lowest 4 bit
 *
 * */



/*
 *LCD Commands:
 *
 *CLEAR DISPLAY  -->   0x01
 *DISPLAY ON     -->   0x0C
 *SET FUNCTION   -->   0x28
 *Go To 0,0      -->   0x80
 *Go To 0,1      -->   0xC0
 *
 *
 * */


#define     GLCD_UPPER_HALF_STATE        0
#define     GLCD_LOWER_HALF_STATE        1

#define     GLCD_GOTO_0_0_UPPER          0x08
#define     GLCD_GOTO_0_0_LOWER          0x00

#define     GLCD_GOTO_0_1_UPPER          0x0C
#define     GLCD_GOTO_0_1_LOWER          0x00
#define     GLCD_START_COMMAND_INDEX     100

#define     GLCD_DELAY_TICKS             500         /* 0.2 uSec tick tick time and the delay is 100 uSec */
#define     GLCD_STRING_SIZE             33
#define     GLCD_NEW_LINE_SEGMENT        '\n'
#define     GLCD_TAB_SEGMENT             '\t'
#define     GLCD_TERMINATION_SEGMENT     0

#define     SIG_HIGH                     1
#define     SIG_LOW                      0
#define     GLCD_SIG_TRI                 0x2

#define     GLCD_SIG_LOW                 0
#define     GLCD_SIG_HIGH                1

#define     WRITE                        0
#define     READ                         1

#define     GLCD_CMD                     0
#define     GLCD_DATA                    1



#define     GLCD_FIRST_ROW               0
#define     GLCD_SECOND_ROW              1

#define     GLCD_RETURN_HOME             0x02
#define     GLCD_DISPLAY_ON              0x0C
#define     GLCD_SET_FUNCTION            0x28                    /* function set 4-bit,2 line 5x7 dot format */
#define     GLCD_BEGIN_AT_FIRST_ROW      0x80
#define     GLCD_BEGIN_AT_SECOND_ROW     0xC0
#define     GLCD_CLEAR                   0x01


#define     GLCD_voidEnable()                GPIO_voidSetPin(LCD_EN_PORT,LCD_EN_IO)
#define     GLCD_voidDisable()               GPIO_voidClearPin(LCD_EN_PORT,LCD_EN_IO)

#define     GLCD_voidSendCommand()           GPIO_voidClearPin(LCD_RS_PORT,LCD_RS_IO)
#define     GLCD_voidSendData()              GPIO_voidSetPin(LCD_RS_PORT,LCD_RS_IO)


static              u8*  GLCD_PTR        ;
static volatile     u8   GLCD_u8Index    ;
static volatile     u8   GLCD_BUSY       ;
static volatile     u8   GLCD_State      ;
static volatile     u8   Upper_Half     ;
static volatile     u8   Lower_Half     ;



static void voidTimerHandler(void);


#endif /* HAL_LCD_PRIVATE_H_ */




#define GLCD_END_OF_FIRST_LARGE_LINE         112
#define GLCD_LARG_CHAR_SIZE                  14
#define GLCD_SMALL_CHAR_SIZE                 12
#define GLCD_SECOND_LINE_START               32
#define GLCD_NEW_LINE_SEGMENT               '\n'
#define GLCD_END_OF_FIRST_SMALL_LINE         118

#define GLCD_ClrarA0()          GPIO_voidClearPin(GPIO_PORT06 , GPIO_PIN_0)
#define GLCD_SetA0()            GPIO_voidSetPin(GPIO_PORT06 , GPIO_PIN_0)
#define GLCD_ClearReset()       GPIO_voidClearPin(GPIO_PORT05, GPIO_PIN_7)
#define GLCD_SetReset()         GPIO_voidSetPin(GPIO_PORT05, GPIO_PIN_7)

#endif /* 03_HAL_GLCD_GLCD_PRIVATE_H_ */
