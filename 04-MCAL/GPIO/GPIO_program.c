/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   21 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/* Including Libraries*/
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include <msp430.h>

/* Including own driver header files */
#include "GPIO_config.h"
#include "GPIO_interface.h"
#include "GPIO_private.h"


void GPIO_voidInitPin(u8  GPIO_PORT, u8 GPIO_PIN, u8 GPIO_Mode)
{
    GPIO_TypeDef* GPIO_Port_Ptr= GPIO_PORT_BASE(GPIO_PORT);
    switch(GPIO_Mode)
      {
      case GPIO_MODE_IN_FL_NO_IT:
        GPIO_Port_Ptr->PSEL0 &= ~GPIO_PIN;
        GPIO_Port_Ptr->PDIR &= ~GPIO_PIN;
        GPIO_Port_Ptr->PREN &= ~GPIO_PIN;
        GPIO_Port_Ptr->PIE &= ~GPIO_PIN;
        break;
      case GPIO_MODE_IN_PU_NO_IT:
        GPIO_Port_Ptr->PSEL0 &= ~GPIO_PIN;
        GPIO_Port_Ptr->PDIR &= ~GPIO_PIN;
        GPIO_Port_Ptr->PREN |= GPIO_PIN;
        GPIO_Port_Ptr->POUT |= GPIO_PIN;
        GPIO_Port_Ptr->PIE &= ~GPIO_PIN;
        break;
      case GPIO_MODE_IN_PD_NO_IT:
        GPIO_Port_Ptr->PSEL0 &= ~GPIO_PIN;
        GPIO_Port_Ptr->PDIR &= ~GPIO_PIN;
        GPIO_Port_Ptr->PREN |= GPIO_PIN;
        GPIO_Port_Ptr->POUT &= ~GPIO_PIN;
        GPIO_Port_Ptr->PIE &= ~GPIO_PIN;
        break;
      case GPIO_MODE_IN_FL_IT_HL:
        GPIO_Port_Ptr->PSEL0 &= ~GPIO_PIN;
        GPIO_Port_Ptr->PDIR &= ~GPIO_PIN;
        GPIO_Port_Ptr->PREN &= ~GPIO_PIN;
//        GPIO_Port_Ptr->PIE |= GPIO_PIN;
        GPIO_Port_Ptr->PIES |= GPIO_PIN;
        GPIO_Port_Ptr->PIFG &= ~GPIO_PIN;
        break;
      case GPIO_MODE_IN_FL_IT_LH:
        GPIO_Port_Ptr->PSEL0 &= ~GPIO_PIN;
        GPIO_Port_Ptr->PDIR &= ~GPIO_PIN;
        GPIO_Port_Ptr->PREN &= ~GPIO_PIN;
//        GPIO_Port_Ptr->PIE |= GPIO_PIN;
        GPIO_Port_Ptr->PIES &= ~GPIO_PIN;
        GPIO_Port_Ptr->PIFG &= ~GPIO_PIN;
        break;
      case GPIO_MODE_IN_PU_IT_HL:
        GPIO_Port_Ptr->PSEL0 &= ~GPIO_PIN;
        GPIO_Port_Ptr->PDIR &= ~GPIO_PIN;
        GPIO_Port_Ptr->PREN |= GPIO_PIN;
        GPIO_Port_Ptr->POUT |= GPIO_PIN;
//        GPIO_Port_Ptr->PIE |= GPIO_PIN;
        GPIO_Port_Ptr->PIES |= GPIO_PIN;
        GPIO_Port_Ptr->PIFG &= ~GPIO_PIN;
        break;
      case GPIO_MODE_IN_PU_IT_LH:
        GPIO_Port_Ptr->PSEL0 &= ~GPIO_PIN;
        GPIO_Port_Ptr->PDIR &= ~GPIO_PIN;
        GPIO_Port_Ptr->PREN |= GPIO_PIN;
        GPIO_Port_Ptr->POUT |= GPIO_PIN;
//        GPIO_Port_Ptr->PIE |= GPIO_PIN;
        GPIO_Port_Ptr->PIES &= ~GPIO_PIN;
        GPIO_Port_Ptr->PIFG &= ~GPIO_PIN;
        break;
      case GPIO_MODE_IN_PD_IT_HL:
        GPIO_Port_Ptr->PSEL0 &= ~GPIO_PIN;
        GPIO_Port_Ptr->PDIR &= ~GPIO_PIN;
        GPIO_Port_Ptr->PREN |= GPIO_PIN;
        GPIO_Port_Ptr->POUT &= ~GPIO_PIN;
//        GPIO_Port_Ptr->PIE |= GPIO_PIN;
        GPIO_Port_Ptr->PIES |= GPIO_PIN;
        GPIO_Port_Ptr->PIFG &= ~GPIO_PIN;
        break;
      case GPIO_MODE_IN_PD_IT_LH:
        GPIO_Port_Ptr->PSEL0 &= ~GPIO_PIN;
        GPIO_Port_Ptr->PDIR &= ~GPIO_PIN;
        GPIO_Port_Ptr->PREN |= GPIO_PIN;
        GPIO_Port_Ptr->POUT &= ~GPIO_PIN;
//        GPIO_Port_Ptr->PIE |= GPIO_PIN;
        GPIO_Port_Ptr->PIES &= ~GPIO_PIN;
        GPIO_Port_Ptr->PIFG &= ~GPIO_PIN;
        break;
      case GPIO_MODE_OUT_LOW:
        GPIO_Port_Ptr->PSEL0 &= ~GPIO_PIN;
        GPIO_Port_Ptr->POUT &= ~GPIO_PIN;
        GPIO_Port_Ptr->PDIR |= GPIO_PIN;
        GPIO_Port_Ptr->PIE &= ~GPIO_PIN;
        break;
      case GPIO_MODE_OUT_HIGH:
        GPIO_Port_Ptr->PSEL0 &= ~GPIO_PIN;
        GPIO_Port_Ptr->POUT |= GPIO_PIN;
        GPIO_Port_Ptr->PDIR |= GPIO_PIN;
        GPIO_Port_Ptr->PIE &= ~GPIO_PIN;
        break;
      case GPIO_MODE_PER_IN:
        GPIO_Port_Ptr->PSEL0 |= GPIO_PIN;
        GPIO_Port_Ptr->PDIR &= ~GPIO_PIN;
        break;
      case GPIO_MODE_PER_OUT:
        GPIO_Port_Ptr->PSEL0 |= GPIO_PIN;
        GPIO_Port_Ptr->PDIR |= GPIO_PIN;
        break;
      }
}
void GPIO_voidInitAllPins(void)
{
    const u8 PinStatus[]={
                          GPIO_PORT01_PIN_0_MODE,
                          GPIO_PORT01_PIN_1_MODE,
                          GPIO_PORT01_PIN_2_MODE,
                          GPIO_PORT01_PIN_3_MODE,
                          GPIO_PORT01_PIN_4_MODE,
                          GPIO_PORT01_PIN_5_MODE,
                          GPIO_PORT01_PIN_6_MODE,
                          GPIO_PORT01_PIN_7_MODE,

                          GPIO_PORT02_PIN_0_MODE,
                          GPIO_PORT02_PIN_1_MODE,
                          GPIO_PORT02_PIN_2_MODE,
                          GPIO_PORT02_PIN_3_MODE,
                          GPIO_PORT02_PIN_4_MODE,
                          GPIO_PORT02_PIN_5_MODE,
                          GPIO_PORT02_PIN_6_MODE,
                          GPIO_PORT02_PIN_7_MODE,

                          GPIO_PORT03_PIN_0_MODE,
                          GPIO_PORT03_PIN_1_MODE,
                          GPIO_PORT03_PIN_2_MODE,
                          GPIO_PORT03_PIN_3_MODE,
                          GPIO_PORT03_PIN_4_MODE,
                          GPIO_PORT03_PIN_5_MODE,
                          GPIO_PORT03_PIN_6_MODE,
                          GPIO_PORT03_PIN_7_MODE,

                          GPIO_PORT04_PIN_0_MODE,
                          GPIO_PORT04_PIN_1_MODE,
                          GPIO_PORT04_PIN_2_MODE,
                          GPIO_PORT04_PIN_3_MODE,
                          GPIO_PORT04_PIN_4_MODE,
                          GPIO_PORT04_PIN_5_MODE,
                          GPIO_PORT04_PIN_6_MODE,
                          GPIO_PORT04_PIN_7_MODE,

                          GPIO_PORT05_PIN_0_MODE,
                          GPIO_PORT05_PIN_1_MODE,
                          GPIO_PORT05_PIN_2_MODE,
                          GPIO_PORT05_PIN_3_MODE,
                          GPIO_PORT05_PIN_4_MODE,
                          GPIO_PORT05_PIN_5_MODE,
                          GPIO_PORT05_PIN_6_MODE,
                          GPIO_PORT05_PIN_7_MODE,

                          GPIO_PORT06_PIN_0_MODE,
                          GPIO_PORT06_PIN_1_MODE,
                          GPIO_PORT06_PIN_2_MODE,
                          GPIO_PORT06_PIN_3_MODE,
                          GPIO_PORT06_PIN_4_MODE,
                          GPIO_PORT06_PIN_5_MODE,
                          GPIO_PORT06_PIN_6_MODE,
                          GPIO_PORT06_PIN_7_MODE,

                          GPIO_PORT07_PIN_0_MODE,
                          GPIO_PORT07_PIN_1_MODE,
                          GPIO_PORT07_PIN_2_MODE,
                          GPIO_PORT07_PIN_3_MODE,
                          GPIO_PORT07_PIN_4_MODE,
                          GPIO_PORT07_PIN_5_MODE,
                          GPIO_PORT07_PIN_6_MODE,
                          GPIO_PORT07_PIN_7_MODE,

                          GPIO_PORT08_PIN_0_MODE,
                          GPIO_PORT08_PIN_1_MODE,
                          GPIO_PORT08_PIN_2_MODE,
                          GPIO_PORT08_PIN_3_MODE,
                          GPIO_PORT08_PIN_4_MODE,
                          GPIO_PORT08_PIN_5_MODE,
                          GPIO_PORT08_PIN_6_MODE,
                          GPIO_PORT08_PIN_7_MODE,

                          GPIO_PORT09_PIN_0_MODE,
                          GPIO_PORT09_PIN_1_MODE,
                          GPIO_PORT09_PIN_2_MODE,
                          GPIO_PORT09_PIN_3_MODE,
                          GPIO_PORT09_PIN_4_MODE,
                          GPIO_PORT09_PIN_5_MODE,
                          GPIO_PORT09_PIN_6_MODE,
                          GPIO_PORT09_PIN_7_MODE,

                          GPIO_PORT10_PIN_0_MODE,
                          GPIO_PORT10_PIN_1_MODE,
                          GPIO_PORT10_PIN_2_MODE,
                          GPIO_PORT10_PIN_3_MODE,
                          GPIO_PORT10_PIN_4_MODE,
                          GPIO_PORT10_PIN_5_MODE,
                          GPIO_PORT10_PIN_6_MODE,
                          GPIO_PORT10_PIN_7_MODE,

                          GPIO_PORT11_PIN_0_MODE,
                          GPIO_PORT11_PIN_1_MODE,
                          GPIO_PORT11_PIN_2_MODE,
                          GPIO_PORT11_PIN_3_MODE,
//                          GPIO_PORT11_PIN_4_MODE,
//                          GPIO_PORT11_PIN_5_MODE,
//                          GPIO_PORT11_PIN_6_MODE,
//                          GPIO_PORT11_PIN_7_MODE,
    };
    P1DIR = 0xFF;
    P1OUT = 0x00;
    P2DIR = 0xFF;
    P2OUT = 0x00;

    P3DIR = 0xFF;
    P3OUT = 0x00;
    P4DIR = 0xFF;
    P4OUT = 0x00;

    P5DIR = 0xFF;
    P5OUT = 0x00;
    P6DIR = 0xFF;
    P6OUT = 0x00;

    P7DIR = 0xFF;
    P7OUT = 0x00;
    P8DIR = 0xFF;
    P8OUT = 0x00;

    P9DIR = 0xFF;
    P9OUT = 0x00;
    P10DIR = 0xFF;
    P10OUT = 0x00;

    PFDIR=0xFFFF;
    PFOUT=0x0000;
    volatile u8 i=0,pin,port;
   for(i=0 ; i < GPIO_NO_PINS ;i++)
   {
       pin  = GPIO_PIN_0 << (i % 8) ;
       port = i / 8 ;
       GPIO_voidInitPin( port , pin , PinStatus[i] ) ;
//       switch (port)
//       {
//           case 0 :  GPIO_voidInitPin( GPIO_PORT01 , pin , PinStatus[i] ) ;    break ;
//           case 1 :  GPIO_voidInitPin( GPIO_PORT02 , pin , PinStatus[i] ) ;    break ;
//           case 2 :  GPIO_voidInitPin( GPIO_PORT03 , pin , PinStatus[i] ) ;    break ;
//           case 3 :  GPIO_voidInitPin( GPIO_PORT04 , pin , PinStatus[i] ) ;    break ;
//           case 4 :  GPIO_voidInitPin( GPIO_PORT05 , pin , PinStatus[i] ) ;    break ;
//           case 5 :  GPIO_voidInitPin( GPIO_PORT06 , pin , PinStatus[i] ) ;    break ;
//           case 6 :  GPIO_voidInitPin( GPIO_PORT07 , pin , PinStatus[i] ) ;    break ;
//           case 7 :  GPIO_voidInitPin( GPIO_PORT08 , pin , PinStatus[i] ) ;    break ;
//           case 8 :  GPIO_voidInitPin( GPIO_PORT09 , pin , PinStatus[i] ) ;    break ;
//           case 9 :  GPIO_voidInitPin( GPIO_PORT10 , pin , PinStatus[i] ) ;    break ;
//           case 10:  GPIO_voidInitPin( GPIO_PORT11 , pin , PinStatus[i] ) ;    break ;
//       }
   }
}
void GPIO_voidDisableAllPins_LPM(void)
{
    PORT01->PDIR=0XFF;  /*setting the direction to output*/
    PORT01->POUT=0X00;  /*setting the output to low*/

    PORT02->PDIR=0XFF;  /*setting the direction to output*/
    PORT02->POUT=0X00;  /*setting the output to low*/

    PORT03->PDIR=0XFF;  /*setting the direction to output*/
    PORT03->POUT=0X00;  /*setting the output to low*/

    PORT04->PDIR=0XFF;  /*setting the direction to output*/
    PORT04->POUT=0X00;  /*setting the output to low*/

    PORT05->PDIR=0XFF;  /*setting the direction to output*/
    PORT05->POUT=0X00;  /*setting the output to low*/

    PORT06->PDIR=0XFF;  /*setting the direction to output*/
    PORT06->POUT=0X00;  /*setting the output to low*/

    PORT07->PDIR=0XFF;  /*setting the direction to output*/
    PORT07->POUT=0X00;  /*setting the output to low*/

    PORT08->PDIR=0XFF;  /*setting the direction to output*/
    PORT08->POUT=0X00;  /*setting the output to low*/

    PORT09->PDIR=0XFF;  /*setting the direction to output*/
    PORT09->POUT=0X00;  /*setting the output to low*/

    PORT10->PDIR=0XFF;  /*setting the direction to output*/
    PORT10->POUT=0X00;  /*setting the output to low*/

    PORT11->PDIR=0XFF;  /*setting the direction to output*/
    PORT11->POUT=0X00;  /*setting the output to low*/


}
void GPIO_voidSetPin(u8  GPIO_PORT, u8 GPIO_PIN)
{
    GPIO_TypeDef* GPIO_Port_Ptr= GPIO_PORT_BASE(GPIO_PORT);
    GPIO_Port_Ptr->POUT |= GPIO_PIN;
}

void GPIO_voidClearPin(u8  GPIO_PORT, u8 GPIO_PIN)
{
    GPIO_TypeDef* GPIO_Port_Ptr= GPIO_PORT_BASE(GPIO_PORT);
    GPIO_Port_Ptr->POUT &= ~GPIO_PIN;
}
void GPIO_voidSetPinValue(u8  GPIO_PORT, u8 GPIO_PIN, u8 Value)
{
    GPIO_TypeDef* GPIO_Port_Ptr= GPIO_PORT_BASE(GPIO_PORT);
    if(Value)  GPIO_Port_Ptr->POUT |=  GPIO_PIN ;
    else       GPIO_Port_Ptr->POUT &= ~GPIO_PIN ;
}
void GPIO_voidTogglePin(u8  GPIO_PORT, u8 GPIO_PIN)
{
    GPIO_TypeDef* GPIO_Port_Ptr= GPIO_PORT_BASE(GPIO_PORT);
    GPIO_Port_Ptr->POUT ^= GPIO_PIN;
}
u8   GPIO_u8ReadPin(u8  GPIO_PORT, u8 GPIO_PIN)
{
    GPIO_TypeDef* GPIO_Port_Ptr= GPIO_PORT_BASE(GPIO_PORT);
    u8 Local_u8ReturnValue=0;
    if(GPIO_Port_Ptr->PIN & GPIO_PIN)
        Local_u8ReturnValue = 1 ;
    return Local_u8ReturnValue ;
}
void GPIO_voidEnablePinInterrupt(u8  GPIO_PORT, u8 GPIO_PIN)
{
    GPIO_TypeDef* GPIO_Port_Ptr= GPIO_PORT_BASE(GPIO_PORT);
    GPIO_Port_Ptr->PIE |=GPIO_PIN;
}
void GPIO_voidDisablePinInterrupt(u8  GPIO_PORT, u8 GPIO_PIN)
{
    GPIO_TypeDef* GPIO_Port_Ptr= GPIO_PORT_BASE(GPIO_PORT);
    GPIO_Port_Ptr->PIE &= ~GPIO_PIN;
}
u8   GPIO_u8GetInterruptStatus(u8  GPIO_PORT, u8 GPIO_PIN)
{
    GPIO_TypeDef* GPIO_Port_Ptr= GPIO_PORT_BASE(GPIO_PORT);
    u8 ret_val = 0 ;
    if(GPIO_Port_Ptr->PIFG & GPIO_PIN)
    {
        ret_val = 1;
        GPIO_Port_Ptr->PIFG = 0 ;
    }
    else
        ret_val = 0;
    return ret_val;
}

void GPIO_voidSetPinInterruptEdge(u8  GPIO_PORT, u8 GPIO_PIN,u8 Edge)
{
    GPIO_TypeDef* GPIO_Port_Ptr= GPIO_PORT_BASE(GPIO_PORT);
    GPIO_Port_Ptr->PIES &=~GPIO_PIN;
    GPIO_Port_Ptr->PIES |= Edge ? GPIO_PIN : 0 ;

}
u8 GPIO_voidGetPinInterruptEdge(u8  GPIO_PORT, u8 GPIO_PIN)
{
    u8 Edge = GPIO_LOW_TO_HIGH;
    GPIO_TypeDef* GPIO_Port_Ptr= GPIO_PORT_BASE(GPIO_PORT);
    if( GPIO_Port_Ptr->PIES & GPIO_PIN)
        Edge = GPIO_HIGH_TO_LOW ;
    return Edge;


}
/*************************************** Interrupt Section ***********************************/
void GPIO_voidSetCallBack(u8 GPIO_PORT,u8 GPIO_PIN ,void (*Copy_FPtr)(void))
{
    u8 Local_u8Index = 0 ;
    while(GPIO_PIN >> ++Local_u8Index);
    GPIO_INTERRUPT_PTR[GPIO_PORT][Local_u8Index-1] = Copy_FPtr ;
}

ISR(PORT1_VECTOR,PORT1_Handler)
{
    switch(__even_in_range(P1IV,P1IV_P1IFG7))
    {
        case P1IV_NONE:
            break;

        case P1IV_P1IFG0:
            GPIO_INTERRUPT_PTR[GPIO_PORT01][0]();
            break;

        case P1IV_P1IFG1:
            GPIO_INTERRUPT_PTR[GPIO_PORT01][1]();
            break;

        case P1IV_P1IFG2:
            GPIO_INTERRUPT_PTR[GPIO_PORT01][2]();
            break;

        case P1IV_P1IFG3:
            GPIO_INTERRUPT_PTR[GPIO_PORT01][3]();
            break;

        case P1IV_P1IFG4:
            GPIO_INTERRUPT_PTR[GPIO_PORT01][4]();
            break;

        case P1IV_P1IFG5:
            GPIO_INTERRUPT_PTR[GPIO_PORT01][5]();
            break;

        case P1IV_P1IFG6:
            GPIO_INTERRUPT_PTR[GPIO_PORT01][6]();
            break;

        case P1IV_P1IFG7:
            GPIO_INTERRUPT_PTR[GPIO_PORT01][7]();
            break;
    }
}


ISR(PORT2_VECTOR,PORT2_Handler)
{
    switch(__even_in_range(P2IV,P2IV_P2IFG7))
    {
        case P2IV_NONE:
            break;

        case P2IV_P2IFG0:
            GPIO_INTERRUPT_PTR[GPIO_PORT01][0]();
            break;

        case P2IV_P2IFG1:
            GPIO_INTERRUPT_PTR[GPIO_PORT02][1]();
            break;

        case P2IV_P2IFG2:
            GPIO_INTERRUPT_PTR[GPIO_PORT02][2]();
            P2IFG &=~P2IV_P2IFG2;
            break;

        case P2IV_P2IFG3:
            GPIO_INTERRUPT_PTR[GPIO_PORT02][3]();
            P2IFG &=~P2IV_P2IFG3;
            break;

        case P2IV_P2IFG4:
            GPIO_INTERRUPT_PTR[GPIO_PORT02][4]();
            break;

        case P2IV_P2IFG5:
            GPIO_INTERRUPT_PTR[GPIO_PORT02][5]();
            break;

        case P2IV_P2IFG6:
            GPIO_INTERRUPT_PTR[GPIO_PORT02][6]();
            break;

        case P2IV_P2IFG7:
            GPIO_INTERRUPT_PTR[GPIO_PORT02][7]();
            break;
    }
}

