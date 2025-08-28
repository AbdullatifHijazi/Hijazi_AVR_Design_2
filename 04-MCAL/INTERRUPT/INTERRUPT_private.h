/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   9 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_INTERRUPT_INTERRUPT_PRIVATE_H_
#define _MCAL_INTERRUPT_INTERRUPT_PRIVATE_H_


#define __PRAGMA__(x) _Pragma(#x)

#define ISR(VECTOR,Handle_ISR) \
__PRAGMA__(vector = VECTOR) \
__interrupt void Handle_ISR(void)





static void (*INTERRUPT_ADC10[1])(void)       = {NULLPTR}   ;

static void (*INTERRUPT_SD24[4])(void)        = {NULLPTR}   ;

static void (*INTERRUPT_DMA[3])(void)         = {NULLPTR}   ;

static void (*INTERRUPT_PORT1[8])(void)       = {NULLPTR}   ;

static void (*INTERRUPT_PORT2[8])(void)       = {NULLPTR}   ;

static void (*INTERRUPT_USART0[2])(void)      = {NULLPTR}   ;

static void (*INTERRUPT_USART1[2])(void)      = {NULLPTR}   ;

static void (*INTERRUPT_USART2[2])(void)      = {NULLPTR}   ;

static void (*INTERRUPT_USART3[2])(void)      = {NULLPTR}   ;

static void ( *INTERRUPT_USART3_RECEIVE )(u8) =  NULLPTR    ;

static void (*INTERRUPT_TIMERA[4])(void)      = {NULLPTR}   ;










#endif /* 04_MCAL_INTERRUPT_INTERRUPT_PRIVATE_H_ */
