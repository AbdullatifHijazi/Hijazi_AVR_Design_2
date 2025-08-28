/*
 * GLCD_interface.h
 *
 *  Created on: 01/08/2022
 *      Author: ahmed.elsayed
 */



#ifndef _HAL_GLCD_GLCD_INTERFACE_H_
#define _HAL_GLCD_GLCD_INTERFACE_H_


#include <00-LIB/STD_TYPES/STD_TYPES.h>

#undef FIXED_WIDTH

#define     GLCD_IS_BUSY                 1
#define     GLCD_IS_READY                0

#define ev1                                  0x81
#define ev2                                  0x3F
#define GLCD_ON                              0xAF
#define GLCD_OFF                             0xAE

#define SET_SEG_DIR                          0xA0
#define GLCD_SEG_DIR_NORMAL                  0xA1

#define ALL_PIXELS_ON                        0xA5
#define ALL_PIXELS_OFF                       0xA4
#define GLCD_BAIS                            0xA2
#define GLCD_COM_DIR                         0xC8    //Reverse vertical display direction
#define GLCD_COM_DIR_NORMAL                  0xC0
#define GLCD_POWER_CONTROL                  ((0x28)|(dat))
#define GLCD_REG_RATIO                      (0x20)|((rr)&(0x07))
#define GLCD_NOP                              0xE3

#define GLCD_RR                  0x25  //0<=rr<=7  contrast control


#define GLCD_POWERCTRL_VF        0x29 // 0x29: Control built-in power circuit
#define GLCD_POWERCTRL_VR        0x2A // 0x2a: Control built-in power circuit
#define GLCD_POWERCTRL_VB        0x2C // 0x2c: Control built-in power circuit
#define GLCD_POWERCTRL1          0x2E // 0x2F: Control built-in power circuit
#define GLCD_POWERCTRL2          0x2F


#define  GLCD_SETSTARTLINE        0x40 // 0x40-7f: Set display start line
# define  GLCD_STARTLINE_MASK     0x3F


#define GLCD_SETPAGESTART        0xB0 // 0xb0-b7: Set page start address
# define GLCD_PAGESTART_MASK     0x07

#define GLCD_SETCOLL             0x00 //0x00-0x0f: Set lower column address
#define GLCD_COLL_MASK           0x0F
#define GLCD_SETCOLH             0x10 // 0x10-0x1f: Set higher column address
#define GLCD_COLH_MASK           0x0F

#define GLCD_DISPNORMAL          0xA6  //Normal display ; screen--> white  text--> black
#define GLCD_DISPINVERSE         0xA7 //Inverse display ; screen--> black  text--> white

#define GLCD_DISPRAM             0xA4 // 0xa4: Resume to RAM content display
#define GLCD_DISPENTIRE          0xA5 // 0xa5: Entire display ON

#define GLCD_BIAS_1_9            0xA2 ////bias 1.9 at duty cycle 1.65
#define GLCD_BIAS_1_7            0xA3 // //bias 1.7 duty cycle 1.65

#define GLCD_SOFTRST             0XE2 //software reset




void GLCD_Int();
void GLCD_Reset();
void GLCD_SendCommand(u8 command);
void GLCD_Write(u8 data);
void GLCD_SetEv();
void GLCD_GoToColRow(u8 col_x , u8 row_y);
void GLCD_GoToColuman(u8 col_x);
void GLCD_GoToRow(u8 row_y);
void GLCD_ClearScreen(void);
void GLCD_WriteLargString(u8* str);
void GLCD_WriteSmallString(u8* str);
void GLCD_SendChar(u8 Row ,u8 Col ,u8 c);

#endif /* 03_HAL_GLCD_GLCD_INTERFACE_H_ */
