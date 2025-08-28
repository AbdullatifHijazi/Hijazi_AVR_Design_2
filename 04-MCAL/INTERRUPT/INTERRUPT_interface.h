/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   9 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_INTERRUPT_INTERRUPT_INTERFACE_H_
#define _MCAL_INTERRUPT_INTERRUPT_INTERFACE_H_



#define     INTERRUPT_ADC10_CALLBACK        0
#define     INTERRUPT_ADC10_MEMORY          0

#define     INTERRUPT_SD24_CALLBACK         1
#define     INTERRUPT_SD24_CH0              0
#define     INTERRUPT_SD24_CH1              1
#define     INTERRUPT_SD24_CH2              2
#define     INTERRUPT_SD24_CH3              3

#define     INTERRUPT_DMA_CALLBACK          2
#define     INTERRUPT_DMA_CH0               0
#define     INTERRUPT_DMA_CH1               1
#define     INTERRUPT_DMA_CH2               2

#define     INTERRUPT_PORT1_CALLBACK        3
#define     INTERRUPT_PORT1_PIN0            0
#define     INTERRUPT_PORT1_PIN1            1
#define     INTERRUPT_PORT1_PIN2            2
#define     INTERRUPT_PORT1_PIN3            3
#define     INTERRUPT_PORT1_PIN4            4
#define     INTERRUPT_PORT1_PIN5            5
#define     INTERRUPT_PORT1_PIN6            6
#define     INTERRUPT_PORT1_PIN7            7

#define     INTERRUPT_PORT2_CALLBACK        4
#define     INTERRUPT_PORT2_PIN0            0
#define     INTERRUPT_PORT2_PIN1            1
#define     INTERRUPT_PORT2_PIN2            2
#define     INTERRUPT_PORT2_PIN3            3
#define     INTERRUPT_PORT2_PIN4            4
#define     INTERRUPT_PORT2_PIN5            5
#define     INTERRUPT_PORT2_PIN6            6
#define     INTERRUPT_PORT2_PIN7            7

#define     INTERRUPT_USART0_CALLBACK       5
#define     INTERRUPT_USART0_TX             0
#define     INTERRUPT_USART0_RX             1

#define     INTERRUPT_USART1_CALLBACK       6
#define     INTERRUPT_USART1_TX             0
#define     INTERRUPT_USART1_RX             1

#define     INTERRUPT_USART2_CALLBACK       7
#define     INTERRUPT_USART2_TX             0
#define     INTERRUPT_USART2_RX             1

#define     INTERRUPT_USART3_CALLBACK       8
#define     INTERRUPT_USART3_TX             0
#define     INTERRUPT_USART3_RX             1

#define     INTERRUPT_TIMERA_CALLBACK       9
#define     INTERRUPT_TIMERA0               0
#define     INTERRUPT_TIMERA1               1
#define     INTERRUPT_TIMERA2               2
#define     INTERRUPT_TIMERA3               3

void INTERRUPT_voidEnableGlobalInterrupt();
void INTERRUPT_voidDisableGlobalInterrupt();
void INTERRUPT_voidSetCallBack(u8 copy_u8interrupt
                              ,u8 copy_u8IterruptIndex
                              , void (*copy_PtrToFunction)(void));
void INTERRUPT_voidSetUSART3Receive(void(*PTR)(u8));

#endif /* 04_MCAL_INTERRUPT_INTERRUPT_INTERFACE_H_ */
