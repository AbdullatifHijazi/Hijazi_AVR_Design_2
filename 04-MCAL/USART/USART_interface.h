
/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   26 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/
#ifndef _MCAL_USART_USART_INTERFACE_H_
#define _MCAL_USART_USART_INTERFACE_H_



typedef struct UART_struct
{
  volatile u16   UCACTLW0;
  volatile u32   datafill_1;
  volatile u16   UCABRW;
  volatile u16   UCAMCTL;
  volatile u16   UCASTATW;
  volatile u8  UCARXBUF;
  volatile u8  datafill_2;
  volatile u8  UCATXBUF;
  volatile u8  datafill_3;
  volatile u8  UCAABCTL;
  volatile u8  datafill_4;
  volatile u8  UCAIRTCTL;
  volatile u8  UCAIRRCTL;
  volatile u8  datafill_5[6];
  volatile u16   UCAIE;
  volatile u16   UCAIFG;
  volatile u16   UCAIV;
} UART_TypeDef;

typedef struct UART_data
{
  u32 uiBaudRate;
  u8 uiDataBit;
  u8 uiParity;
} UART_CfgData;


#define UART0_BASE                                   (0x05C0)
#define UART1_BASE                                   (0x05E0)
#define UART2_BASE                                   (0x0600)
#define UART3_BASE                                   (0x0620)

#define UART0                                        ((UART_TypeDef *)UART0_BASE)
#define UART1                                        ((UART_TypeDef *)UART1_BASE)
#define UART2                                        ((UART_TypeDef *)UART2_BASE)
#define UART3                                        ((UART_TypeDef *)UART3_BASE)

#define USART_NO_OF_CHANNELS                        4
#define USART0_INTERRUPT                            0
#define USART1_INTERRUPT                            1
#define USART2_INTERRUPT                            2
#define USART3_INTERRUPT                            3

#define UART_NO_PARITY                              (u8)0x00
#define UART_EVEN_PARITY                            (u8)0x01
#define UART_ODD_PARITY                             (u8)0x02

#define UART_SEVEN_DATA_BITS                        (u8)0x00
#define UART_EIGHT_DATA_BITS                        (u8)0x01

#define USART_TRANSMIT_COMPLETE_INTERRUPT_ENABLE    (0x0008)
#define USART_START_BIT_INTERRUPT_ENABLE            (0x0004)
#define USART_RECEIVE_INTERRUPT_ENABLE              (0x0001)
#define USART_TRANSMIT_INTERRUPT_ENABLE             (0x0002)

#define USART_TRANSMIT_FLAG                         UCTXIFG
#define USART_RECEIVE_FLAG                          UCRXIFG

#define UART_TX_INTERRUPT_ENABLE                    (0x0008)
#define UART_RX_INTERRUPT_ENABLE                    (0x0001)

#define BAUD_RATE_300                                300
#define BAUD_RATE_600                                600
#define BAUD_RATE_1200                               1200
#define BAUD_RATE_2400                               2400
#define BAUD_RATE_4800                               4800
#define BAUD_RATE_9600                               9600
#define BAUD_RATE_19200                              19200
#define BAUD_RATE_38400                              38400
#define BAUD_RATE_57600                              57600
#define BAUD_RATE_115200                             115200
#define BAUD_RATE_256000                             256000


void USART_voidInitAllUarts(void);

void USART_voidInit(UART_TypeDef* USART_Ptr, UART_CfgData* USART_Cfg_Param);

void USART_voidSendByte(UART_TypeDef* USART_Ptr, u8 data);

void USART_voidSendByteAsynch(UART_TypeDef* USART_Ptr, u8 data);

void USART_voidSendFrame(UART_TypeDef* USART_Ptr, u8* data_ptr);

void USART_voidSendString(UART_TypeDef* USART_Ptr,u8* Copy_u8String);

void USART_voidSendArray(UART_TypeDef* USART_Ptr, u8* data_ptr,u8 data_size);

void USART_voidEnableInterrupt(UART_TypeDef* USART_Ptr , u16 USART_Interrupt_Mask);

void USART_voidDisableInterrupt(UART_TypeDef* USART_Ptr , u16 USART_Interrupt_Mask);

u8   UASRT_u8GetInterruptStatus(UART_TypeDef* USART_Ptr,u16 USART_Interrupt_Flag)  ;

void USART_voidClearInterruptFlag(UART_TypeDef* USART_Ptr,u16 USART_Interrupt_Flag);

void USART_voidSetReceiveCallBack(u8 Copy_u8UartInterrupt ,  void (*Copy_FPtr)(u8)) ;

void USART_voidSetTransmitCallBack(u8 Copy_u8UartInterrupt , void (*Copy_FPtr)(void) );


#endif /* 04_MCAL_USART_USART_INTERFACE_H_ */
