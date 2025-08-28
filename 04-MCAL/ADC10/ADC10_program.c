/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   24 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include "ADC10_config.h"
#include "ADC10_interface.h"
#include "ADC10_private.h"
#include <msp430.h>


void ADC10_voidInit(void)
{
    REFCTL0 |= ADC10_INTERNAL_REF +                     /* Configure internal 2V reference*/
               REFON;                                   /*Enabling the internal reference voltage */

    ADC10CTL0  &= ~(ADC10ON + ADC10ENC + ADC10SC);      /*! Turn OFF ADC10_A Module & Clear Interrupt Registers */
    ADC10IE    &= 0x0000;                               /*! Reset ALL interrupt enables */
    ADC10IFG   &= 0x0000;                               /*! Reset ALL interrupt flags */
    ADC10CTL0   = ADC10ON    ;                           /*! Set ADC10_A Control 0 */

        /*! Set ADC10_A Control 1 */
    ADC10CTL1  |= ADC10SHP
                | ADC10DIV_7                            /*! Set Clock Divider to divide by  8  */
                | ADC10_A_CLOCKSOURCE_MCLK;             /*! Setup Clock Source */

        /*! Set ADC10_A Control 2 */
        ADC10CTL2 |=  ADC10REFBURST
                     |ADC10PDIV_2                   /*! Set Clock Pre-Divider */
                     |ADC10RES                                   /*! Default resolution to 10-bits */
                     |ADC10SR ;                     /*customizing the sampling rate of the ADC 200kps -->0 50kps -->1(reduces the current consumption of this buffer.)  */

        ADC10MCTL0|=ADC10SREF_1;                    /* selecting the external reference pins to V_R+ =VREF V_R-= AVSS  */
}

u16  ADC10_u16ReadAnalogeVoltage(u8 copy_u8Channel)
{
//    u32 Voltage ;
    ADC10CTL0  &= ~(ADC10ENC);                              // reseting the ENC bit
    ADC10MCTL0  = ADC10SREF_1 + copy_u8Channel;             // selecting the ADC Channel
    ADC10CTL1  |= ADC10_SINGLECHANNEL;                      // configuring the ADC to single channel mode
    ADC10CTL0  |= ADC10ENC + ADC10SC;                       // Enabling conversion and starting conversion
    while( 0 == (ADC10IFG & ADC10IFG0) );                   // Polling until the flag of (conversion has been ended)
//    Voltage = (u32)ADC10MEM0 *  ADC10_REF_VALUE * ADC10_VOLTAGE_DIVIDER /ADC10_RESOLUTION ;
    return ADC10MEM0;
}

void ADC10_voidStartConversion(u8 copy_u8conversionsequence)
{
    ADC10CTL0  &= ~(ADC10ENC);                              //reset the enable bit
    ADC10CTL1  |= copy_u8conversionsequence;                //assign the mode of the conversion
    ADC10CTL0  |= ADC10ENC + ADC10SC;                       //start of the conversion

}
void ADC10_voidStartChannelConversion(u8 Copy_u8ChannelId)
{
    ADC10CTL0  &= ~ADC10ENC;                              // reseting the ENC bit
    ADC10MCTL0 &=  ~(ADC10INCH_15) ;                      // Clearing previous channel selection
    ADC10MCTL0 |= Copy_u8ChannelId;                              // selecting the ADC Channel
    ADC10CTL0  |=   ADC10SC | ADC10ENC ;                      // Enabling conversion and starting conversion
}
void ADC10_voidEnableInterrupt(u8 copy_u8interrupt)
{
    ADC10IE |=copy_u8interrupt;                             // setting the corresponding bit of interrupt
}

void ADC10_voidDisableInterrupt(u8 copy_u8interrupt)
{
    ADC10IE &= ~copy_u8interrupt;                           // Clearing the corresponding bit
}

/************************************** Interrupt Section ***************************************/

void ADC10_voidSetCallBack(void (*Copy_FPtr)(u16,u8))
{
    ADC10_INTERRUPT_PTR = Copy_FPtr ;
}
ISR(ADC10_VECTOR,ADC10_Handler)
{
    switch ( __even_in_range(ADC10IV,ADC10IV_ADC10IFG) )
    {
        case ADC10IV_NONE:
           break;
       case ADC10IV_ADC10OVIFG:
           ADC10IFG &= ~ADC10OVIFG;
           break;
       case ADC10IV_ADC10TOVIFG:
           ADC10IFG &= ~ADC10TOVIFG;
           break;
       case ADC10IV_ADC10HIIFG:
           ADC10IFG &= ~ADC10HIIFG;
           break;
       case ADC10IV_ADC10LOIFG:
           ADC10IFG &= ~ADC10LOIFG;
           break;
       case ADC10IV_ADC10INIFG:
           ADC10IFG &= ~ADC10INIFG;
           break;
       case ADC10IV_ADC10IFG:
           ADC10_INTERRUPT_PTR((u16)ADC10MEM0,ADC10MCTL0&ADC10INCH_15 );
           ADC10IFG &= ~ADC10IFG0;
           break;

    }
}
