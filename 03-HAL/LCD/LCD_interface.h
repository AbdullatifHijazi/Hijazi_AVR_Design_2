/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   19 May 2022                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _HAL_LCD_LCD_INTERFACE_H_
#define _HAL_LCD_LCD_INTERFACE_H_
#include<STD_TYPES.h>


#define     LCD_IS_BUSY                 1
#define     LCD_IS_READY                0




void LCD_voidInit(void) ;

void LCD_voidGotoXY(u8 copy_u8CharIndex,u8 copy_u8LineIndex) ;

void LCD_voidClear() ;

void LCD_voidWriteStringToLCD(u8* str) ;

void LCD_voidWriteStringToLCDAsynch(u8* Copy_u8Ptr) ;

u8  LCD_u8IsBusy(void) ;


#endif /* 03_HAL_LCD_LCD_INTERFACE_H_ */
