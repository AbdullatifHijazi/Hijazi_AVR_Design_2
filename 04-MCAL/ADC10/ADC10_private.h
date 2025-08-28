/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   24 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_ADC10_ADC10_PRIVATE_H_
#define _MCAL_ADC10_ADC10_PRIVATE_H_

#define     ADC10_RESOLUTION        1024

/***************************************************************************/
/*                     Internal Reference                                  */
/***************************************************************************/

#define     ADC10_INTERNAL_REF_1_5          REFVSEL_0
#define     ADC10_INTERNAL_REF_2_0          REFVSEL_1
#define     ADC10_INTERNAL_REF_2_5          REFVSEL_2

#if (ADC10_INTERNAL_REF == ADC10_INTERNAL_REF_2_5)
#define     ADC10_REF_VALUE     2500
#elif   (ADC10_INTERNAL_REF == ADC10_INTERNAL_REF_2_0)
#define     ADC10_REF_VALUE     2000
#elif (ADC10_INTERNAL_REF == ADC10_INTERNAL_REF_1_5)
#define     ADC10_REF_VALUE     1500
#endif

/***************************************************************************/


/***************************************************************************/
/*                     ADC10 Clock Source                                  */
/***************************************************************************/


#define ADC10_A_CLOCKSOURCE_ADC10OSC                              (ADC10SSEL_0)
#define ADC10_A_CLOCKSOURCE_ACLK                                  (ADC10SSEL_1)
#define ADC10_A_CLOCKSOURCE_MCLK                                  (ADC10SSEL_2)
#define ADC10_A_CLOCKSOURCE_SMCLK                                 (ADC10SSEL_3)

/***************************************************************************/

static void (*ADC10_INTERRUPT_PTR) (u16,u8) = NULLPTR ;



#endif /* 04_MCAL_ADC10_ADC10_PRIVATE_H_ */
