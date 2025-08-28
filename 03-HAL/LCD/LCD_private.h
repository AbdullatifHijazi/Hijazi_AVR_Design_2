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


#define     LCD_UPPER_HALF_STATE        0
#define     LCD_LOWER_HALF_STATE        1

#define     LCD_GOTO_0_0_UPPER          0x08
#define     LCD_GOTO_0_0_LOWER          0x00

#define     LCD_GOTO_0_1_UPPER          0x0C
#define     LCD_GOTO_0_1_LOWER          0x00
#define     LCD_START_COMMAND_INDEX     100

#define     LCD_DELAY_TICKS             500         /* 0.2 uSec tick tick time and the delay is 100 uSec */
#define     LCD_STRING_SIZE             33
#define     LCD_NEW_LINE_SEGMENT        '\n'
#define     LCD_TAB_SEGMENT             '\t'
#define     LCD_TERMINATION_SEGMENT     0

#define     SIG_HIGH                    1
#define     SIG_LOW                     0
#define     LCD_SIG_TRI                 0x2

#define     LCD_SIG_LOW                 0
#define     LCD_SIG_HIGH                1

#define     WRITE                       0
#define     READ                        1

#define     LCD_CMD                     0
#define     LCD_DATA                    1



#define     LCD_FIRST_ROW               0
#define     LCD_SECOND_ROW              1

#define     LCD_RETURN_HOME             0x02
#define     LCD_DISPLAY_ON              0x0C
#define     LCD_SET_FUNCTION            0x28                    /* function set 4-bit,2 line 5x7 dot format */
#define     LCD_BEGIN_AT_FIRST_ROW      0x80
#define     LCD_BEGIN_AT_SECOND_ROW     0xC0
#define     LCD_CLEAR                   0x01


#define     LCD_voidEnable()                GPIO_voidSetPin(LCD_EN_PORT,LCD_EN_IO)
#define     LCD_voidDisable()               GPIO_voidClearPin(LCD_EN_PORT,LCD_EN_IO)

#define     LCD_voidSendCommand()           GPIO_voidClearPin(LCD_RS_PORT,LCD_RS_IO)
#define     LCD_voidSendData()              GPIO_voidSetPin(LCD_RS_PORT,LCD_RS_IO)


static              u8*  LCD_PTR        ;
static volatile     u8   LCD_u8Index    ;
static volatile     u8   LCD_BUSY       ;
static volatile     u8   LCD_State      ;
static volatile     u8   Upper_Half     ;
static volatile     u8   Lower_Half     ;



static void voidTimerHandler(void);


#endif /* HAL_LCD_PRIVATE_H_ */
