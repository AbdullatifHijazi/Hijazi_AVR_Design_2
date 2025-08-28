/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   24 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_ADC10_ADC10_INTERFACE_H_
#define _MCAL_ADC10_ADC10_INTERFACE_H_

#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"


/***************************************************************************/
/*                           ADC Channels                                  */
/***************************************************************************/

#define     ADC10_CH0                           0
#define     ADC10_CH1                           1
#define     ADC10_CH2                           2
#define     ADC10_CH3                           3
#define     ADC10_CH4                           4
#define     ADC10_CH5                           5

/***************************************************************************/

/***************************************************************************/
/*                           ADC interrupt Flags                           */
/***************************************************************************/


#define ADC10_TIMEOVERFLOW_INTFLAG                              (ADC10TOVIFG)
#define ADC10_OVERFLOW_INTFLAG                                   (ADC10OVIFG)
#define ADC10_ABOVETHRESHOLD_INTFLAG                             (ADC10HIIFG)
#define ADC10_BELOWTHRESHOLD_INTFLAG                             (ADC10LOIFG)
#define ADC10_INSIDEWINDOW_INTFLAG                               (ADC10INIFG)
#define ADC10_COMPLETED_INTFLAG                                   (ADC10IFG0)

/***************************************************************************/

/***************************************************************************/
/*                             ADC Modes Of Readings                       */
/***************************************************************************/

#define ADC10_SINGLECHANNEL                                   (ADC10CONSEQ_0)
#define ADC10_SEQOFCHANNELS                                   (ADC10CONSEQ_1)
#define ADC10_REPEATED_SINGLECHANNEL                          (ADC10CONSEQ_2)
#define ADC10_REPEATED_SEQOFCHANNELS                          (ADC10CONSEQ_3)

/***************************************************************************/

void ADC10_voidInit(void);

u16  ADC10_u16ReadAnalogeVoltage(u8 copy_u8Channel);

void ADC10_voidStartConversion(u8 copy_u8conversionsequence);

void ADC10_voidEnableInterrupt(u8 copy_u8interrupt);

void ADC10_voidDisableInterrupt(u8 copy_u8interrupt);

void ADC10_voidStartChannelConversion(u8 Copy_u8ChannelId);

void ADC10_voidSetCallBack(void (*Copy_FPtr)(u16,u8));

#endif /* 04_MCAL_ADC10_ADC10_INTERFACE_H_ */
