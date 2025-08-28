/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   26 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_USART_USART_PRIVATE_H_
#define _MCAL_USART_USART_PRIVATE_H_




#define GENERAL_SYSTEM_CLOCK            25000


#if(GENERAL_SYSTEM_CLOCK==8000) /*! FREQUENCY SYSTEM = 8MHZ */

#define UCBRx96     52
#define UCACTLW96   0x4911


#define UCBRx192 26
#define UCACTLW192  0XC601

#define UCBRx384 13
#define UCACTLW384  0X8401

#define UCBRx576 8
#define UCACTLW576  0Xf7A1

#define UCBRx1152 4
#define UCACTLW1152  0X5551

#define UCBRx256 1
#define UCACTLW256  0X44F1

#elif(GENERAL_SYSTEM_CLOCK==16000)   /*! FREQUENCY SYSTEM = 16MHZ */

#define UCBRx96     104
#define UCACTLW96   0xD631


#define UCBRx192 52
#define UCACTLW192  0X4911

#define UCBRx384 26
#define UCACTLW384  0XB601

#define UCBRx576 17
#define UCACTLW576  0XDD51

#define UCBRx1152 8
#define UCACTLW1152  0XF7A1

#define UCBRx2304 4
#define UCACTLW2304  0X5551

#define UCBRx256 3
#define UCACTLW256  0XAAE1

#elif(GENERAL_SYSTEM_CLOCK==25000)   /*! FREQUENCY SYSTEM = 25MHZ */

#define UCBRx96     163
#define UCACTLW96   0x55D1

#define UCBRx192    81
#define UCACTLW192  0X0461

#define UCBRx384    40
#define UCACTLW384  0X01B1

#define UCBRx576    27
#define UCACTLW576  0X0121

#define UCBRx1152   13
#define UCACTLW1152  0X0091

#define UCBRx256 6
#define UCACTLW256  0XB611

#endif

static void (*FPtr_USART_Transmit[USART_NO_OF_CHANNELS])(void) = {NULLPTR} ;
static void (*FPtr_USART_Receive [USART_NO_OF_CHANNELS])(u8)   = {NULLPTR} ;






#endif /* 04_MCAL_USART_USART_PRIVATE_H_ */
