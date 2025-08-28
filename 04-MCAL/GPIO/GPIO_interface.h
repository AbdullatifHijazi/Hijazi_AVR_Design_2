/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   21 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef MCAL_DIO_DIO_INTERFACE_H_
#define MCAL_DIO_DIO_INTERFACE_H_


void GPIO_voidInitPin(u8  GPIO_PORT, u8 GPIO_PIN, u8 GPIO_Mode);

void GPIO_voidInitAllPins(void);

void GPIO_voidDisableAllPins_LPM(void);

void GPIO_voidSetPin(u8  GPIO_PORT, u8 GPIO_PIN);

void GPIO_voidClearPin(u8  GPIO_PORT, u8 GPIO_PIN);

void GPIO_voidTogglePin(u8  GPIO_PORT, u8 GPIO_PIN);

void GPIO_voidSetPinValue(u8  GPIO_PORT, u8 GPIO_PIN, u8 Value);

u8   GPIO_u8ReadPin(u8  GPIO_PORT, u8 GPIO_PIN);

void GPIO_voidEnablePinInterrupt(u8  GPIO_PORT, u8 GPIO_PIN);

void GPIO_voidDisablePinInterrupt(u8  GPIO_PORT, u8 GPIO_PIN);

u8   GPIO_u8GetInterruptStatus(u8  GPIO_PORT, u8 GPIO_PIN);

void GPIO_voidSetCallBack(u8 GPIO_PORT,u8 GPIO_PIN ,void (*Copy_FPtr)(void));

void GPIO_voidSetPinInterruptEdge(u8  GPIO_PORT, u8 GPIO_PIN,u8 Edge);

u8   GPIO_voidGetPinInterruptEdge(u8  GPIO_PORT, u8 GPIO_PIN);

/***************************************************************************/
/*                         PORTs                                           */
/***************************************************************************/

#define     GPIO_PORT01             0
#define     GPIO_PORT02             1
#define     GPIO_PORT03             2
#define     GPIO_PORT04             3
#define     GPIO_PORT05             4
#define     GPIO_PORT06             5
#define     GPIO_PORT07             6
#define     GPIO_PORT08             7
#define     GPIO_PORT09             8
#define     GPIO_PORT10             9
#define     GPIO_PORT11             10

/***************************************************************************/

/***************************************************************************/
/*                          Pins                                           */
/***************************************************************************/

#define  GPIO_PIN_0       ((u8)BIT0)
#define  GPIO_PIN_1       ((u8)BIT1)
#define  GPIO_PIN_2       ((u8)BIT2)
#define  GPIO_PIN_3       ((u8)BIT3)
#define  GPIO_PIN_4       ((u8)BIT4)
#define  GPIO_PIN_5       ((u8)BIT5)
#define  GPIO_PIN_6       ((u8)BIT6)
#define  GPIO_PIN_7       ((u8)BIT7)

/***************************************************************************/

/***************************************************************************/
/*                     Pin Modes                                           */
/***************************************************************************/


#define    GPIO_MODE_IN_FL_NO_IT            (u8) 0       /*Input mode, Floating, No Interrpts*/
#define    GPIO_MODE_IN_PU_NO_IT            (u8) 1       /*Input mode, Pull-up, No Interrpts*/
#define    GPIO_MODE_IN_PD_NO_IT            (u8) 2       /*Input mode, Pull-down, No Interrpts*/
#define    GPIO_MODE_IN_FL_IT_HL            (u8) 3       /*Input mode, Floating, Interrupt(High to Low edge)*/
#define    GPIO_MODE_IN_FL_IT_LH            (u8) 4       /*Input mode, Floating, Interrupt(Low to High edge)*/
#define    GPIO_MODE_IN_PU_IT_HL            (u8) 5       /*Input mode, Pull-up, Interrupt(High to Low edge)*/
#define    GPIO_MODE_IN_PU_IT_LH            (u8) 6       /*Input mode, Pull-up, Interrupt(Low to High edge)*/
#define    GPIO_MODE_IN_PD_IT_HL            (u8) 7       /*Input mode, Pull-down, Interrupt(High to Low edge)*/
#define    GPIO_MODE_IN_PD_IT_LH            (u8) 8       /*Input mode, Pull-down, Interrupt(Low to High edge)*/
#define    GPIO_MODE_OUT_LOW                (u8) 9       /*Output mode, Low initial value*/
#define    GPIO_MODE_OUT_HIGH               (u8) 10      /*Output mode, High initial value*/
#define    GPIO_MODE_PER_IN                 (u8) 11      /*Peripheral mode, Input*/
#define    GPIO_MODE_PER_OUT                (u8) 12      /*Peripheral mode, Output*/

/***************************************************************************/

#define   GPIO_LOW_TO_HIGH                      0
#define   GPIO_HIGH_TO_LOW                      1

#endif /* MCAL_DIO_DIO_INTERFACE_H_ */
