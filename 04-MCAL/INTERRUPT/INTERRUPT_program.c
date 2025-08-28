/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   9 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/


#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include <msp430.h>
#include <msp430f5xx_6xxgeneric.h>
#include <intrinsics.h>

#include "INTERRUPT_config.h"
#include "INTERRUPT_interface.h"
#include "INTERRUPT_private.h"


void INTERRUPT_voidEnableGlobalInterrupt(void)
{
    _enable_interrupts();
}


void INTERRUPT_voidDisableGlobalInterrupt(void)
{
    _disable_interrupts();
}


void INTERRUPT_voidSetCallBack(u8 copy_u8interrupt ,u8 copy_u8IterruptIndex , void (*copy_PtrToFunction)(void))
{
    switch(copy_u8interrupt)
    {
        case INTERRUPT_ADC10_CALLBACK:
            INTERRUPT_ADC10[copy_u8IterruptIndex]= copy_PtrToFunction;
            break;

        case INTERRUPT_SD24_CALLBACK:
            INTERRUPT_SD24[copy_u8IterruptIndex]=copy_PtrToFunction;
            break;

        case INTERRUPT_DMA_CALLBACK:
            INTERRUPT_DMA[copy_u8IterruptIndex]=copy_PtrToFunction;
            break;

        case INTERRUPT_PORT1_CALLBACK:
            INTERRUPT_PORT1[copy_u8IterruptIndex]=copy_PtrToFunction;
            break;

        case INTERRUPT_PORT2_CALLBACK:
            INTERRUPT_PORT2[copy_u8IterruptIndex]=copy_PtrToFunction;
            break;

        case INTERRUPT_USART0_CALLBACK:
            INTERRUPT_USART0[copy_u8IterruptIndex]=copy_PtrToFunction;
            break;

        case INTERRUPT_USART1_CALLBACK:
            INTERRUPT_USART1[copy_u8IterruptIndex]=copy_PtrToFunction;
            break;

        case INTERRUPT_USART2_CALLBACK:
            INTERRUPT_USART2[copy_u8IterruptIndex]=copy_PtrToFunction;
            break;

        case INTERRUPT_USART3_CALLBACK:
                INTERRUPT_USART3[copy_u8IterruptIndex]=copy_PtrToFunction;
            break;

        case INTERRUPT_TIMERA_CALLBACK:
            INTERRUPT_TIMERA[copy_u8IterruptIndex]=copy_PtrToFunction;
            break;
    }
}

//void INTERRUPT_voidSetUSART3Receive(void(*PTR)(u8))
//{
//    INTERRUPT_USART3_RECEIVE = PTR;
//}

//ISR(SD24B_VECTOR,SD24_B_iHandler)
//{
//    switch ( __even_in_range(SD24BIV, SD24BIV_SD24IFG3) ) // change it in case of 7 channels
//    {
//        case SD24BIV_NONE:
//            break;
//
//        case SD24BIV_SD24IFG0:
//            INTERRUPT_SD24[INTERRUPT_SD24_CH0]();
//            break;
//
//        case SD24BIV_SD24IFG1:
//            INTERRUPT_SD24[INTERRUPT_SD24_CH1]();
//            break;
//
//        case SD24BIV_SD24IFG2:
//            INTERRUPT_SD24[INTERRUPT_SD24_CH2]();
//            break;
//
//        case SD24BIV_SD24IFG3:
//            INTERRUPT_SD24[INTERRUPT_SD24_CH3]();
//            break;
//
//        case SD24BIV_SD24OVIFG:
//            break;
//
//        case SD24BIV_SD24TRGIFG:
//            break;
//
//
//    }
//}


//ISR(DMA_VECTOR,DMA_Handler)
//{
//    switch(__even_in_range(DMAIV,DMAIV_DMA2IFG))
//    {
//        case DMAIV_NONE:
//            break;
//
//        case DMAIV_DMA0IFG:
//            INTERRUPT_DMA[INTERRUPT_DMA_CH0]();
//            DMA0CTL&= ~DMAIFG ;
//            break;
//
//        case DMAIV_DMA1IFG:
//            INTERRUPT_DMA[INTERRUPT_DMA_CH1]();
//            DMA1CTL &= ~DMAIFG;
//            break;
//
//        case DMAIV_DMA2IFG:
//            INTERRUPT_DMA[INTERRUPT_DMA_CH2]();
//            DMA2CTL &= ~DMAIFG;
//            break;
//    }
//}



//ISR(ADC10_VECTOR,ADC10_Handler)
//{
//    switch ( __even_in_range(ADC10IV,ADC10IV_ADC10IFG) )
//    {
//        case ADC10IV_NONE:
//           break;
//       case ADC10IV_ADC10OVIFG:
//           ADC10IFG &= ~ADC10OVIFG;
//           break;
//       case ADC10IV_ADC10TOVIFG:
//           ADC10IFG &= ~ADC10TOVIFG;
//           break;
//       case ADC10IV_ADC10HIIFG:
//           ADC10IFG &= ~ADC10HIIFG;
//           break;
//       case ADC10IV_ADC10LOIFG:
//           ADC10IFG &= ~ADC10LOIFG;
//           break;
//       case ADC10IV_ADC10INIFG:
//           ADC10IFG &= ~ADC10INIFG;
//           break;
//       case ADC10IV_ADC10IFG:
//           INTERRUPT_ADC10[INTERRUPT_ADC10_MEMORY]();
//           ADC10IFG &= ~ADC10IFG0;
//           break;
//
//    }
//}


//ISR(USCI_A0_VECTOR,USART0_Handler)
//{
//    switch( __even_in_range(UCA0IV,USCI_UART_UCTXCPTIFG) )
//    {
//    case USCI_NONE: // Vector 0: No interrupts
//        break;
//    case USCI_UART_UCRXIFG:      // Vector 2: UCRXIFG ---  Receive buffer full; Interrupt Flag
//        INTERRUPT_USART0[INTERRUPT_USART0_RX]();
//        UCA0IFG &= ~UCRXIFG ;
//        break;
//    case USCI_UART_UCTXIFG:      // Vector 4: UCTXIFG ---- Transmit buffer empty; Interrupt Flag
//        /*!TODO: call your handler here */
//
//        UCA0IFG &= ~UCTXIFG ;
//        break;
//    case USCI_UART_UCSTTIFG:     // Vector 6: UCSTTIFG --- Start bit received; Interrupt Flag
//        /*!TODO: call your handler here */
//
//        UCA0IFG &= ~UCSTTIFG ;
//        break;
//    case USCI_UART_UCTXCPTIFG:   // Vector 8: UCTXCPTIFG ---- Transmit complete; Interrupt Flag
//        /*!TODO: call your handler here */
//        INTERRUPT_USART0[INTERRUPT_USART0_TX]();
//        UCA0IFG &= ~UCTXCPTIFG ;
//        break;
//    default:
//        UCA0IFG = 0 ;
//        break;
//    }
//
//}
//
//
//ISR(USCI_A1_VECTOR,USART1_Handler)
//{
//    switch( __even_in_range(UCA1IV,USCI_UART_UCTXCPTIFG) )
//    {
//    case USCI_NONE: // Vector 0: No interrupts
//        break;
//    case USCI_UART_UCRXIFG:      // Vector 2: UCRXIFG ---  Receive buffer full; Interrupt Flag
//        INTERRUPT_USART1[INTERRUPT_USART1_RX]();
//        UCA1IFG &= ~UCRXIFG ;
//        break;
//    case USCI_UART_UCTXIFG:      // Vector 4: UCTXIFG ---- Transmit buffer empty; Interrupt Flag
//        /*!TODO: call your handler here */
//
//        UCA1IFG &= ~UCTXIFG ;
//        break;
//    case USCI_UART_UCSTTIFG:     // Vector 6: UCSTTIFG --- Start bit received; Interrupt Flag
//        /*!TODO: call your handler here */
//
//        UCA1IFG &= ~UCSTTIFG ;
//        break;
//    case USCI_UART_UCTXCPTIFG:   // Vector 8: UCTXCPTIFG ---- Transmit complete; Interrupt Flag
//        /*!TODO: call your handler here */
//        INTERRUPT_USART1[INTERRUPT_USART1_TX]();
//        UCA1IFG &= ~UCTXCPTIFG ;
//        break;
//    default:
//        UCA1IFG = 0 ;
//        break;
//    }
//}
//
//
//ISR(USCI_A2_VECTOR,USART2_Handler)
//{
//    switch( __even_in_range(UCA2IV,USCI_UART_UCTXCPTIFG) )
//    {
//    case USCI_NONE: // Vector 0: No interrupts
//        break;
//    case USCI_UART_UCRXIFG:      // Vector 2: UCRXIFG ---  Receive buffer full; Interrupt Flag
//        INTERRUPT_USART2[INTERRUPT_USART2_RX]();
//        UCA2IFG &= ~UCRXIFG ;
//        break;
//    case USCI_UART_UCTXIFG:      // Vector 4: UCTXIFG ---- Transmit buffer empty; Interrupt Flag
//        /*!TODO: call your handler here */
//
//        UCA2IFG &= ~UCTXIFG ;
//        break;
//    case USCI_UART_UCSTTIFG:     // Vector 6: UCSTTIFG --- Start bit received; Interrupt Flag
//        /*!TODO: call your handler here */
//
//        UCA0IFG &= ~UCSTTIFG ;
//        break;
//    case USCI_UART_UCTXCPTIFG:   // Vector 8: UCTXCPTIFG ---- Transmit complete; Interrupt Flag
//        /*!TODO: call your handler here */
//        INTERRUPT_USART2[INTERRUPT_USART2_TX]();
//        UCA2IFG &= ~UCTXCPTIFG ;
//        break;
//    default:
//        UCA2IFG = 0 ;
//        break;
//    }
//}
//
//
//ISR(USCI_A3_VECTOR,USART3_Handler)
//{
//    switch( __even_in_range(UCA3IV,USCI_UART_UCTXCPTIFG) )
//    {
//    case USCI_NONE: // Vector 0: No interrupts
//        break;
//    case USCI_UART_UCRXIFG:      // Vector 2: UCRXIFG ---  Receive buffer full; Interrupt Flag
////        INTERRUPT_USART3[INTERRUPT_USART3_RX]();
//        INTERRUPT_USART3_RECEIVE(UCA3RXBUF_L);
//        UCA3IFG &= ~UCRXIFG ;
//        break;
//    case USCI_UART_UCTXIFG:      // Vector 4: UCTXIFG ---- Transmit buffer empty; Interrupt Flag
//        /*!TODO: call your handler here */
//
//        UCA3IFG &= ~UCTXIFG ;
//        break;
//    case USCI_UART_UCSTTIFG:     // Vector 6: UCSTTIFG --- Start bit received; Interrupt Flag
//        /*!TODO: call your handler here */
//
//        UCA3IFG &= ~UCSTTIFG ;
//        break;
//    case USCI_UART_UCTXCPTIFG:   // Vector 8: UCTXCPTIFG ---- Transmit complete; Interrupt Flag
//        /*!TODO: call your handler here */
//        INTERRUPT_USART3[INTERRUPT_USART3_TX]();
//        UCA3IFG &= ~UCTXCPTIFG ;
//        break;
//    default:
//        UCA3IFG = 0 ;
//        break;
//    }
//}


//ISR(PORT1_VECTOR,PORT1_Handler)
//{
//    switch(__even_in_range(P1IV,P1IV_P1IFG7))
//    {
//        case P1IV_NONE:
//            break;
//
//        case P1IV_P1IFG0:
//            INTERRUPT_PORT1[INTERRUPT_PORT1_PIN0]();
//            break;
//
//        case P1IV_P1IFG1:
//            INTERRUPT_PORT1[INTERRUPT_PORT1_PIN1]();
//            break;
//
//        case P1IV_P1IFG2:
//            INTERRUPT_PORT1[INTERRUPT_PORT1_PIN2]();
//            break;
//
//        case P1IV_P1IFG3:
//            INTERRUPT_PORT1[INTERRUPT_PORT1_PIN3]();
//            break;
//
//        case P1IV_P1IFG4:
//            INTERRUPT_PORT1[INTERRUPT_PORT1_PIN4]();
//            break;
//
//        case P1IV_P1IFG5:
//            INTERRUPT_PORT1[INTERRUPT_PORT1_PIN5]();
//            break;
//
//        case P1IV_P1IFG6:
//            INTERRUPT_PORT1[INTERRUPT_PORT1_PIN6]();
//            break;
//
//        case P1IV_P1IFG7:
//            INTERRUPT_PORT1[INTERRUPT_PORT1_PIN7]();
//            break;
//    }
//}
//
//
//ISR(PORT2_VECTOR,PORT2_Handler)
//{
//    switch(__even_in_range(P2IV,P2IV_P2IFG7))
//    {
//        case P2IV_NONE:
//            break;
//
//        case P2IV_P2IFG0:
//            INTERRUPT_PORT2[INTERRUPT_PORT2_PIN0]();
//            break;
//
//        case P2IV_P2IFG1:
//            INTERRUPT_PORT2[INTERRUPT_PORT2_PIN1]();
//            break;
//
//        case P2IV_P2IFG2:
//            INTERRUPT_PORT2[INTERRUPT_PORT2_PIN2]();
//            P2IFG &=~P2IV_P2IFG2;
//            break;
//
//        case P2IV_P2IFG3:
//            INTERRUPT_PORT2[INTERRUPT_PORT2_PIN3]();
//            P2IFG &=~P2IV_P2IFG3;
//            break;
//
//        case P2IV_P2IFG4:
//            INTERRUPT_PORT2[INTERRUPT_PORT2_PIN4]();
//            break;
//
//        case P2IV_P2IFG5:
//            INTERRUPT_PORT2[INTERRUPT_PORT2_PIN5]();
//            break;
//
//        case P2IV_P2IFG6:
//            INTERRUPT_PORT2[INTERRUPT_PORT2_PIN6]();
//            break;
//
//        case P2IV_P2IFG7:
//            INTERRUPT_PORT2[INTERRUPT_PORT2_PIN7]();
//            break;
//    }
//}


//ISR(TIMER0_A0_VECTOR ,TIMER0_gHandle_CH0_ISR)
//{
//    INTERRUPT_TIMERA[INTERRUPT_TIMERA0]();
//
//}
//ISR(TIMER0_A1_VECTOR ,TIMER0_gHandle_CH1_ISR)
//{
//    switch(__even_in_range(TA0IV,18))
//       {
//       case TA0IV_NONE:        /* No Interrupt pending */
//           break;
//
//       case TA0IV_TACCR1:      /* Vector 02h:  Capture/compare 1; Interrupt Flag  TA1CCR1_CCIFG   */
//           break;
//       case TA0IV_TACCR2:
//           break;
//       case TA0IV_3:           /* Vector 06h:  Capture/compare 3; Interrupt Flag  Reserved   */
//           break;
//
//       case TA0IV_4:           /* Vector 08h:  Capture/compare 4; Interrupt Flag  Reserved   */
//           break;
//
//       case TA0IV_5:           /* Vector 10h:  Capture/compare 5; Interrupt Flag  Reserved   */
//           break;
//
//       case TA0IV_6:           /* Vector 12h:  Capture/compare 6; Interrupt Flag  Reserved   */
//           break;
//
//       case TA0IV_TAIFG:       /* Vector 14h:  Timer overflow; Interrupt Flag: TA1CTL TAIFG;   */
//           break;
//
//       default:
//           break;
//       }
//
//}
//ISR(TIMER1_A0_VECTOR ,TIMER1_gHandle_CH0_ISR)
//{
//    INTERRUPT_TIMERA[INTERRUPT_TIMERA1]();
//}
//
//ISR(TIMER1_A1_VECTOR ,TIMER1_gHandle_CH1_ISR)
//{
//    switch(__even_in_range(TA1IV,18))
//    {
//        case TA1IV_NONE:        /* No Interrupt pending */
//            break;
//
//        case TA1IV_TACCR1:      /* Vector 02h:  Capture/compare 1; Interrupt Flag  TA1CCR1_CCIFG   */
//            break;
//
//        case TA1IV_3:           /* Vector 06h:  Capture/compare 3; Interrupt Flag  Reserved   */
//            break;
//
//        case TA1IV_4:           /* Vector 08h:  Capture/compare 4; Interrupt Flag  Reserved   */
//            break;
//
//        case TA1IV_5:           /* Vector 10h:  Capture/compare 5; Interrupt Flag  Reserved   */
//            break;
//
//        case TA1IV_6:           /* Vector 12h:  Capture/compare 6; Interrupt Flag  Reserved   */
//            break;
//
//        case TA1IV_TAIFG:       /* Vector 14h:  Timer overflow; Interrupt Flag: TA1CTL TAIFG;   */
//            break;
//
//        default:
//            break;
//
//    }
//
//}
//
//
//ISR(TIMER2_A0_VECTOR ,TIMER2_gHandle_CH0_ISR)
//{
//    INTERRUPT_TIMERA[INTERRUPT_TIMERA2]();
//}
//
//ISR(TIMER2_A1_VECTOR ,TIMER2_gHandle_CH1_ISR)
//{
//    switch(__even_in_range(TA2IV,18))
//    {
//    case TA2IV_NONE:        /* No Interrupt pending */
//        break;
//
//    case TA2IV_TACCR1:      /* Vector 02h:  Capture/compare 1; Interrupt Flag  TA1CCR1_CCIFG   */
//        break;
//
//    case TA2IV_3:           /* Vector 06h:  Capture/compare 3; Interrupt Flag  Reserved   */
//        break;
//
//    case TA2IV_4:           /* Vector 08h:  Capture/compare 4; Interrupt Flag  Reserved   */
//        break;
//
//    case TA2IV_5:           /* Vector 10h:  Capture/compare 5; Interrupt Flag  Reserved   */
//        break;
//
//    case TA2IV_6:           /* Vector 12h:  Capture/compare 6; Interrupt Flag  Reserved   */
//        break;
//
//    case TA2IV_TAIFG:       /* Vector 14h:  Timer overflow; Interrupt Flag: TA1CTL TAIFG;   */
//        break;
//
//    default:
//        break;
//
//    }
//
//}
//ISR(TIMER3_A0_VECTOR ,TIMER3_gHandle_CH0_ISR)
//{
//    INTERRUPT_TIMERA[INTERRUPT_TIMERA3]();
//}
//
//ISR(TIMER3_A1_VECTOR ,TIMER3_gHandle_CH1_ISR)
//{
//    switch( __even_in_range(TA3IV,18)   )
//    {
//        case TA3IV_NONE:        /* No Interrupt pending */
//            break;
//
//        case TA3IV_TACCR1:      /* Vector 02h:  Capture/compare 1; Interrupt Flag  TA1CCR1_CCIFG   */
//            break;
//
//        case TA2IV_3:           /* Vector 06h:  Capture/compare 3; Interrupt Flag  Reserved   */
//            break;
//
//        case TA2IV_4:           /* Vector 08h:  Capture/compare 4; Interrupt Flag  Reserved   */
//            break;
//
//        case TA2IV_5:           /* Vector 10h:  Capture/compare 5; Interrupt Flag  Reserved   */
//            break;
//
//        case TA2IV_6:           /* Vector 12h:  Capture/compare 6; Interrupt Flag  Reserved   */
//            break;
//
//        case TA2IV_TAIFG:       /* Vector 14h:  Timer overflow; Interrupt Flag: TA1CTL TAIFG;   */
//            break;
//
//        default:
//            break;
//
//    }
//}

