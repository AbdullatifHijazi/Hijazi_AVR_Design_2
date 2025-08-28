/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   26 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/* Including Libraries*/

#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include <msp430.h>

/* Including the own driver header files*/

#include "USART_config.h"
#include "USART_interface.h"
#include "USART_private.h"



void USART_voidInitAllUarts(void)
{

}
void USART_voidInit(UART_TypeDef* USART_Ptr, UART_CfgData* USART_Cfg_Param)
{
    volatile u8 temp = 0 ;
    USART_Ptr->UCACTLW0 = 0 ; // adding this line to avoid problem while changing from Aclk to SMCLK and opposite
    USART_Ptr->UCACTLW0 |= UCSWRST;      /*! Configure the USCI with the reset bit held high */
    USART_Ptr->UCACTLW0 |= UCMODE_0;      /*!  select UART mode */
    if(USART_Cfg_Param->uiParity == UART_EVEN_PARITY)
    {
        USART_Ptr->UCACTLW0 |= UCPEN | UCPAR;               /*! set parity to be even parity */
    }
    else if(USART_Cfg_Param->uiParity == UART_NO_PARITY)
    {
        USART_Ptr->UCACTLW0 &= ~ UCPEN;                     /*! set parity to be no parity */
    }
    else if(USART_Cfg_Param->uiParity == UART_ODD_PARITY)
    {
        USART_Ptr->UCACTLW0 |= UCPEN & (~ UCPAR);           /*! set parity to be odd parity */
    }
    if(USART_Cfg_Param->uiDataBit == UART_SEVEN_DATA_BITS)
    {
        USART_Ptr->UCACTLW0 |= UC7BIT;                      /*! set Data bit as 7 bits */
    }
    else if(USART_Cfg_Param->uiDataBit == UART_EIGHT_DATA_BITS)
    {
        USART_Ptr->UCACTLW0 &= ~ UC7BIT;                /*! set Data bit as 8 bits */
    }
    switch(USART_Cfg_Param->uiBaudRate)         /*! select the buad rate as the configration parameter */
        {
        case BAUD_RATE_300:                         /*! set buad rate as 300 */
            USART_Ptr->UCABRW = 0x006D;
            USART_Ptr->UCAMCTL = 0x0004;
            USART_Ptr->UCACTLW0 |= UCSSEL_1;         /*! select ACLK */
            break;
        case BAUD_RATE_600:                         /*! set buad rate as 600 */
            USART_Ptr->UCABRW = 0x0036;
            USART_Ptr->UCAMCTL = 0x000A;
            USART_Ptr->UCACTLW0 |= UCSSEL_1;        /*! select ACLK */
            break;
        case BAUD_RATE_1200:                        /*! set buad rate as 1200 */
            USART_Ptr->UCABRW = 0x0001;
            USART_Ptr->UCAMCTL = 0x25B1;
            USART_Ptr->UCACTLW0 |= UCSSEL_1;        /*!  select ACLK */
            break;
        case BAUD_RATE_2400:                        /*! set buad rate as 2400 */
            USART_Ptr->UCABRW = 0x000D;
            USART_Ptr->UCAMCTL = 0xB600;
            USART_Ptr->UCACTLW0 |= UCSSEL_1;        /*! select ACLK */
            break;
        case BAUD_RATE_4800:                        /*! set buad rate as 4800 */
            USART_Ptr->UCABRW = 0x0006;
            USART_Ptr->UCAMCTL = 0xEE60;
            USART_Ptr->UCACTLW0 |= UCSSEL_1;        /*! select ACLK */
            break;
        case BAUD_RATE_9600:                        /*! set buad rate as 9600 */
            USART_Ptr->UCACTLW0 |= UCSSEL_2;        /*! select SMCLK */
            USART_Ptr->UCABRW  = UCBRx96 ;
            USART_Ptr->UCAMCTL = UCACTLW96;
            break;
        case BAUD_RATE_19200:                       /*! set buad rate as 19200 */
            USART_Ptr->UCABRW = UCBRx192;
            USART_Ptr->UCAMCTL = UCACTLW192;
            USART_Ptr->UCACTLW0 |= UCSSEL_2;        /*! select SMCLK */
            break;
        case BAUD_RATE_38400:                       /*! set buad rate as 38400 */
            USART_Ptr->UCABRW = UCBRx384;
            USART_Ptr->UCAMCTL  = UCACTLW384;
            USART_Ptr->UCACTLW0 |= UCSSEL_2;        /*! select SMCLK  */
            break;
        case BAUD_RATE_57600:                       /*! set buad rate as 57600 */
            USART_Ptr->UCABRW = UCBRx576;
            USART_Ptr->UCAMCTL = UCACTLW576;
            USART_Ptr->UCACTLW0 |= UCSSEL_2;        /*! select SMCLK */
            break;
        case BAUD_RATE_115200:                      /*! set buad rate as 115200 */
            USART_Ptr->UCABRW = UCBRx1152;
            USART_Ptr->UCAMCTL = UCACTLW1152;
            USART_Ptr->UCACTLW0 |= UCSSEL_2;        /*! select SMCLK */
            break;
        case BAUD_RATE_256000:                      /*! set buad rate as 256000 */
            USART_Ptr->UCABRW = UCBRx256;
            USART_Ptr->UCAMCTL = UCACTLW256;
            USART_Ptr->UCACTLW0 |= UCSSEL_2;        /*! select SMCLK */
            break;
        }
        temp = USART_Ptr->UCARXBUF ; // using this part to avoid any pending interrupt
        USART_Ptr->UCATXBUF = 0 ;
        USART_Ptr->UCAIFG = UCTXIFG ;
        USART_Ptr->UCACTLW0 &= ~UCSWRST;             /*! Done configuring so take USCI out of reset*/

}

//#pragma CODE_SECTION(USART_voidSendByte,"Run_From_Ram")
void USART_voidSendByte(UART_TypeDef* USART_Ptr, u8 data)
{
    USART_Ptr->UCATXBUF = data;                 /* putting the data in the buffer */
    while(!(USART_Ptr->UCAIFG & UCTXCPTIFG));   /* waiting until the flag of transmitting is risen */
    USART_Ptr->UCAIFG &= ~UCTXCPTIFG;           /* clearing the flag of the interrupt */
}

void USART_voidSendByteAsynch(UART_TypeDef* USART_Ptr, u8 data)
{
    USART_Ptr->UCATXBUF = data ;
}


//void USART_voidSendFrame(UART_TypeDef* USART_Ptr, u8* data_ptr)
//{
//    u8 i=0;
//    USART_voidDisableInterrupt(USART_Ptr,UART_RX_INTERRUPT_ENABLE);
//    for(i = 0; data_ptr[i]; i++)
//        USART_voidSendByte(USART_Ptr, data_ptr[i]);
//    USART_voidEnableInterrupt(USART_Ptr,UART_RX_INTERRUPT_ENABLE);
//}

void USART_voidSendString(UART_TypeDef* USART_Ptr,u8* Copy_u8String)
{
    u8 Local_u8Index = 0 ;
    while( Copy_u8String[Local_u8Index] )                          /* send the data until the termination of the string -> \0 */
    {
        USART_voidSendByte(USART_Ptr, Copy_u8String[Local_u8Index]); /* send the char and increase the index */
        Local_u8Index++;
    }
}

void USART_voidSendArray(UART_TypeDef* USART_Ptr, u8* data_ptr,u8 data_size)
{
    u8 i=0;
    USART_voidDisableInterrupt(USART_Ptr,UART_RX_INTERRUPT_ENABLE);
    for(i = 0; i < data_size; i++)
        USART_voidSendByte(USART_Ptr, data_ptr[i]);
    USART_voidEnableInterrupt(USART_Ptr,UART_RX_INTERRUPT_ENABLE);
}
void USART_voidEnableInterrupt(UART_TypeDef* USART_Ptr , u16 USART_Interrupt_Mask)
{
    USART_Ptr->UCAIE |= USART_Interrupt_Mask ;   /* set the bit to enable the interrupt */
}
void USART_voidDisableInterrupt(UART_TypeDef* USART_Ptr , u16 USART_Interrupt_Mask)
{
    USART_Ptr->UCAIE &= ~USART_Interrupt_Mask ;  /* clear the bit to disable the interrupt */
}
u8   UASRT_u8GetInterruptStatus(UART_TypeDef* USART_Ptr,u16 USART_Interrupt_Flag)
{
    u8 local_u8Return = 0 ;
    if( USART_Ptr->UCAIFG & USART_Interrupt_Flag) /* Reading the value of the register and return the flag of the required interrupt*/
        local_u8Return = 1 ;
    return local_u8Return ;
}

void USART_voidClearInterruptFlag(UART_TypeDef* USART_Ptr,u16 USART_Interrupt_Flag)
{
    USART_Ptr->UCAIFG &= ~USART_Interrupt_Flag ;
}

/*********************************  Interrupt Section *****************************************/

void USART_voidSetReceiveCallBack(u8 Copy_u8UartInterrupt , void (*Copy_FPtr)(u8))
{
    FPtr_USART_Receive[Copy_u8UartInterrupt]  = Copy_FPtr ;     /*   */
}
void USART_voidSetTransmitCallBack(u8 Copy_u8UartInterrupt , void (*Copy_FPtr)(void))
{
    FPtr_USART_Transmit[Copy_u8UartInterrupt] = Copy_FPtr ;     /*  */
}

ISR(USCI_A0_VECTOR,USART0_Handler)
{
    switch( __even_in_range(UCA0IV,USCI_UART_UCTXCPTIFG) )
    {
    case USCI_NONE: // Vector 0: No interrupts
        break;
    case USCI_UART_UCRXIFG:      // Vector 2: UCRXIFG ---  Receive buffer full; Interrupt Flag
        FPtr_USART_Receive[USART0_INTERRUPT](UCA0RXBUF);
        UCA0IFG &= ~UCRXIFG ;
        break;
    case USCI_UART_UCTXIFG:      // Vector 4: UCTXIFG ---- Transmit buffer empty; Interrupt Flag
        /*!TODO: call your handler here */

        UCA0IFG &= ~UCTXIFG ;
        break;
    case USCI_UART_UCSTTIFG:     // Vector 6: UCSTTIFG --- Start bit received; Interrupt Flag
        /*!TODO: call your handler here */

        UCA0IFG &= ~UCSTTIFG ;
        break;
    case USCI_UART_UCTXCPTIFG:   // Vector 8: UCTXCPTIFG ---- Transmit complete; Interrupt Flag
        /*!TODO: call your handler here */
        FPtr_USART_Transmit[USART0_INTERRUPT]();
        UCA0IFG &= ~UCTXCPTIFG ;
        break;
    default:
        UCA0IFG = 0 ;
        break;
    }

}

ISR(USCI_A1_VECTOR,USART1_Handler)
{
    switch( __even_in_range(UCA1IV,USCI_UART_UCTXCPTIFG) )
    {
    case USCI_NONE: // Vector 0: No interrupts
        break;
    case USCI_UART_UCRXIFG:      // Vector 2: UCRXIFG ---  Receive buffer full; Interrupt Flag
        FPtr_USART_Receive[USART1_INTERRUPT](UCA1RXBUF);
        UCA1IFG &= ~UCRXIFG ;
        break;
    case USCI_UART_UCTXIFG:      // Vector 4: UCTXIFG ---- Transmit buffer empty; Interrupt Flag
        /*!TODO: call your handler here */

        UCA1IFG &= ~UCTXIFG ;
        break;
    case USCI_UART_UCSTTIFG:     // Vector 6: UCSTTIFG --- Start bit received; Interrupt Flag
        /*!TODO: call your handler here */

        UCA1IFG &= ~UCSTTIFG ;
        break;
    case USCI_UART_UCTXCPTIFG:   // Vector 8: UCTXCPTIFG ---- Transmit complete; Interrupt Flag
        /*!TODO: call your handler here */
        FPtr_USART_Transmit[USART1_INTERRUPT]();
        UCA1IFG &= ~UCTXCPTIFG ;
        break;
    default:
        UCA1IFG = 0 ;
        break;
    }
}

ISR(USCI_A2_VECTOR,USART2_Handler)
{
    u8 data ;
    switch( __even_in_range(UCA2IV,USCI_UART_UCTXCPTIFG) )
    {
    case USCI_NONE: // Vector 0: No interrupts
        break;
    case USCI_UART_UCRXIFG:      // Vector 2: UCRXIFG ---  Receive buffer full; Interrupt Flag
        data = UCA2RXBUF ;
        FPtr_USART_Receive[USART2_INTERRUPT](data);
        UCA2IFG &= ~UCRXIFG ;
        break;
    case USCI_UART_UCTXIFG:      // Vector 4: UCTXIFG ---- Transmit buffer empty; Interrupt Flag
        /*!TODO: call your handler here */
        UCA2IFG &= ~UCTXIFG ;
        break;
    case USCI_UART_UCSTTIFG:     // Vector 6: UCSTTIFG --- Start bit received; Interrupt Flag
        /*!TODO: call your handler here */
        UCA0IFG &= ~UCSTTIFG ;
        break;
    case USCI_UART_UCTXCPTIFG:   // Vector 8: UCTXCPTIFG ---- Transmit complete; Interrupt Flag
        /*!TODO: call your handler here */
        FPtr_USART_Transmit[USART2_INTERRUPT]();
        UCA2IFG &= ~UCTXCPTIFG ;
        break;
    default:
        UCA2IFG = 0 ;
        break;
    }
}

ISR(USCI_A3_VECTOR,USART3_Handler)
{
    switch( __even_in_range(UCA3IV,USCI_UART_UCTXCPTIFG) )
    {
    case USCI_NONE: // Vector 0: No interrupts
        break;
    case USCI_UART_UCRXIFG:      // Vector 2: UCRXIFG ---  Receive buffer full; Interrupt Flag
        FPtr_USART_Receive[USART3_INTERRUPT](UCA3RXBUF);
        UCA3IFG &= ~UCRXIFG ;
        break;
    case USCI_UART_UCTXIFG:      // Vector 4: UCTXIFG ---- Transmit buffer empty; Interrupt Flag
        /*!TODO: call your handler here */
        FPtr_USART_Transmit[USART3_INTERRUPT]();
        UCA3IFG &= ~UCTXIFG ;
        break;
    case USCI_UART_UCSTTIFG:     // Vector 6: UCSTTIFG --- Start bit received; Interrupt Flag
        /*!TODO: call your handler here */
        UCA3IFG &= ~UCSTTIFG ;
        break;
    case USCI_UART_UCTXCPTIFG:   // Vector 8: UCTXCPTIFG ---- Transmit complete; Interrupt Flag
        /*!TODO: call your handler here */
        FPtr_USART_Transmit[USART3_INTERRUPT]();
        UCA3IFG &= ~UCTXCPTIFG ;
        break;
    default:
        UCA3IFG = 0 ;
        break;
    }
}
