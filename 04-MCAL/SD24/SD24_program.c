/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   5 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/


#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include "../../00-LIB/Array Math/ARRAY_interface.h"

#include "SD24_config.h"
#include "SD24_interface.h"
#include "SD24_private.h"

#include <msp430.h>
#include <msp430f5xx_6xxgeneric.h>




void SD24_voidInitAllConverters(void)
{

    // Reset all interrupts and flags
    SD24BIE     &= 0x0000; //Reset ALL interrupt enables
    SD24BIFG    &= 0x0000; //Reset ALL interrupt flags
    SD24BTRGCTL &= ~(SD24TRGIE | SD24TRGIFG);

    // Turn off all group conversions
    SD24BCTL1  &= ~(SD24GRP0SC | SD24GRP1SC
                  | SD24GRP2SC | SD24GRP3SC);

    SD24BCTL0  &= ~((SD24DIV4 | SD24DIV3 | SD24DIV2
                | SD24DIV1 | SD24DIV0) | SD24PDIV_7 | SD24SSEL_3 | SD24REFS);

    SD24BCTL0  = SD24_CLOCK_SOURCE       |
                 SD24_CLOCK_PREDIVIDER   |
                 SD24_CLOCK_DIVIDER      |
                 SD24_REFERENCE_VOLTAGE_SOURCE   ;
    SD24BPRE0 = 0x0000 ;
    SD24BPRE1 = 0x0000 ;
    SD24BPRE2 = 0x0000 ;
    SD24BPRE3 = 0x0000 ;
#if defined (__MSP430F67791A__)
    SD24BPRE4 = 0x0000 ;
    SD24BPRE5 = 0x0000 ;
    SD24BPRE6 = 0x0000 ;
#endif
    SD24BTRGOSR = SD24_B_OVERSAMPLE_256 ;
    SD24BTRGPRE = 0x0000;
    SD24BTRGCTL= (SD24_CONVERTER_0_CONVERSION_MODE<<8) |
                    SD24_CONVERTER_0_DAT_ALIGNMENT   |
                    SD24_CONVERTER_0_DATA_FORMAT     |
                    SD24_CONVERTER_0_CONVERSION_START;
/***************************************************************************/

    SD24BCCTL0  = (SD24_CONVERTER_0_CONVERSION_MODE<<8) |
                  SD24_CONVERTER_0_DAT_ALIGNMENT   |
                  SD24_CONVERTER_0_DATA_FORMAT     |
                  SD24_CONVERTER_0_CONVERSION_START;

    SD24BINCTL0 = SD24_CONVERTER_0_CONVERSION_DELAY |
                  SD24_CONVERTER_0_GAIN_SELECT      ;

    SD24BOSR0   = SD24_CONVERTER_0_OSR ;

/***************************************************************************/

    SD24BCCTL1  = (SD24_CONVERTER_1_CONVERSION_MODE<<8) |
                  SD24_CONVERTER_1_DAT_ALIGNMENT   |
                  SD24_CONVERTER_1_DATA_FORMAT     |
                  SD24_CONVERTER_1_CONVERSION_START;

    SD24BINCTL1 = SD24_CONVERTER_1_CONVERSION_DELAY |
                  SD24_CONVERTER_1_GAIN_SELECT      ;

    SD24BOSR1   = SD24_CONVERTER_1_OSR ;

/***************************************************************************/

    SD24BCCTL2  = (SD24_CONVERTER_2_CONVERSION_MODE<<8 )|
                  SD24_CONVERTER_2_DAT_ALIGNMENT   |
                  SD24_CONVERTER_2_DATA_FORMAT     |
                  SD24_CONVERTER_2_CONVERSION_START;

    SD24BINCTL2 = SD24_CONVERTER_2_CONVERSION_DELAY |
                  SD24_CONVERTER_2_GAIN_SELECT      ;

    SD24BOSR2   = SD24_CONVERTER_2_OSR ;

/***************************************************************************/

    SD24BCCTL3  = (SD24_CONVERTER_3_CONVERSION_MODE<<8) |
                  SD24_CONVERTER_3_DAT_ALIGNMENT   |
                  SD24_CONVERTER_3_DATA_FORMAT     |
                  SD24_CONVERTER_3_CONVERSION_START;

    SD24BINCTL3 = SD24_CONVERTER_3_CONVERSION_DELAY |
                  SD24_CONVERTER_3_GAIN_SELECT      ;

    SD24BOSR3   = SD24_CONVERTER_3_OSR ;
#if defined (__MSP430F67791A__)
/***************************************************************************/
    SD24BCCTL4  = (SD24_CONVERTER_4_CONVERSION_MODE<<8 )|
                  SD24_CONVERTER_4_DAT_ALIGNMENT   |
                  SD24_CONVERTER_4_DATA_FORMAT     |
                  SD24_CONVERTER_4_CONVERSION_START;

    SD24BINCTL4 = SD24_CONVERTER_4_CONVERSION_DELAY |
                  SD24_CONVERTER_4_GAIN_SELECT      ;

    SD24BOSR4   = SD24_CONVERTER_4_OSR ;

/***************************************************************************/
    SD24BCCTL5 =  (SD24_CONVERTER_5_CONVERSION_MODE<<8) |
                  SD24_CONVERTER_5_DAT_ALIGNMENT   |
                  SD24_CONVERTER_5_DATA_FORMAT     |
                  SD24_CONVERTER_5_CONVERSION_START;

    SD24BINCTL5 = SD24_CONVERTER_5_CONVERSION_DELAY |
                  SD24_CONVERTER_5_GAIN_SELECT      ;

    SD24BOSR5   = SD24_CONVERTER_5_OSR ;

/***************************************************************************/
    SD24BCCTL6  = (SD24_CONVERTER_6_CONVERSION_MODE<<8) |
                  SD24_CONVERTER_6_DAT_ALIGNMENT      |
                  SD24_CONVERTER_6_DATA_FORMAT        |
                  SD24_CONVERTER_6_CONVERSION_START;

    SD24BINCTL6 = SD24_CONVERTER_6_CONVERSION_DELAY |
                  SD24_CONVERTER_6_GAIN_SELECT      ;

    SD24BOSR6   = SD24_CONVERTER_6_OSR ;

/***************************************************************************/
#endif
    _delay_ms(10);
    SD24_voidLoadOffsetValues();
}

void SD24_voidLoadOffsetValues(void)
{
    u8 Local_u8Channel;
    /*Enable the calibration mode */
    //SD24_voidEnableCalibrationMode();
    /*Check that the values is stored in info c*/
#define USE_STORED_VALUES
#ifdef USE_STORED_VALUES
    if(*(s32*)(SD24_OFFSETS_BASE_ADDRESS) != -1)
    {
        /*if the value already stored in the internal flash so
         * we will load it in the structure of the offsets */
        for(Local_u8Channel = 0 ; Local_u8Channel <SD24_NO_CHANNELS ; Local_u8Channel++ )
        {
            SD24_voidSetGain(Local_u8Channel,SD24_B_GAIN_8);
            SD24_Offset.SD24_CH[Local_u8Channel]= ( (s32*)SD24_OFFSETS_BASE_ADDRESS )[Local_u8Channel];

        }
    }
    else
#endif
    {
        /*using the internal calibration bit */
        for(Local_u8Channel = 0 ; Local_u8Channel <SD24_NO_CHANNELS ; Local_u8Channel++ )
        {
            /*Setting the gain to the working gain -> 8 */
            SD24_voidSetGain(Local_u8Channel,SD24_B_GAIN_8);
            u8 counter;
            for( counter=0;counter < 10 ;counter++)
            {
                SD24_Offset.SD24_CH[Local_u8Channel]+=SD24_u32GetChannelResultSynch(Local_u8Channel);
                _delay_ms(1);
            }
            SD24_Offset.SD24_CH[Local_u8Channel]/=10;
        }
    }
    //SD24_voidDisableCalibrationMode();

}

void SD24_voidRemoveOffsets(SD24_t*Copy_ptrSD24Ch)
{
    u8 Local_u8Channel = 0 ;
    /*check if the gain is 8 if true remove it without any division if the
     * gain is 1 divide the offset by 8 */
    for(Local_u8Channel = 0 ; Local_u8Channel < SD24_NO_CHANNELS ; Local_u8Channel++ )
    {

        if( SD24_u8GetChannelGain(Local_u8Channel) == SD24_B_GAIN_8 )
        {
            Copy_ptrSD24Ch->SD24_CH[Local_u8Channel]-=SD24_Offset.SD24_CH[Local_u8Channel];
        }
        else
        {
            Copy_ptrSD24Ch->SD24_CH[Local_u8Channel]-=(SD24_Offset.SD24_CH[Local_u8Channel]>>3);
        }
    }

}
void SD24_voidLoadBerdinsValues(u16 Copy_BerdinsArray[])
{
    u8  Local_u8Channel      = 0 ;
    u64 Local_u64Coefficient = 0 ;
    /*Looping on all channels burdens*/
    for(Local_u8Channel = 0 ; Local_u8Channel < SD24_NO_CHANNELS ; Local_u8Channel++)
    {
        /*calculate the coefficient according to equation I= ADC*REF*gain/(Resolution* burden)
         * Local_u64Coefficient = Resolution* burden / (REF*gain)  */
        Local_u64Coefficient   = (u64)SD24_RESOLUTION * Copy_BerdinsArray[Local_u8Channel] ;
        Local_u64Coefficient <<=3 ;
        Local_u64Coefficient  /= SD24_VOLTAGE_REF ;
        Local_u64Coefficient  /= 100 ;
        /*Assign the value of the Coefficient to the static array*/
        SD24_Coefficient[Local_u8Channel] = (u32)Local_u64Coefficient ;
    }

}
void SD24_voidCalculateChannelCurrent(s32*Copy_ptrSD24Ch,u8 Copy_u8Channel)
{
    /*Calculate the channel voltage*/
    if(SD24_u8GetChannelGain(Copy_u8Channel) == SD24_B_GAIN_8)
    {
        /*Removing offset only in lower gain*/
        *Copy_ptrSD24Ch -= (s32)SD24_Offset.SD24_CH[Copy_u8Channel];
        *Copy_ptrSD24Ch /= (s32)(SD24_Coefficient[Copy_u8Channel]);
    }
    else
        *Copy_ptrSD24Ch /= (s32)(SD24_Coefficient[Copy_u8Channel] << 3 );


}
u8 SD24_u8GetChannelGain(u8 copy_u8converter)
{
    u16 address = SD24_BASE + (OFS_SD24BINCTL0 + (copy_u8converter * 0x08));
    u8 Local_u8ChannelGain = HWREG16(address) & SD24GAIN_128 ;
    return Local_u8ChannelGain ;
}

void SD24_voidInitSD24_Core(TstSD24_B_initParam* param)
{
    /*! Reset all interrupts and flags */
    SD24BIE    &= 0x0000;                                                                                             /*! Reset ALL interrupt enables */
    SD24BIFG   &= 0x0000;                                                                                             /*! Reset ALL interrupt flags */
    SD24BTRGCTL  &= ~(SD24TRGIE | SD24TRGIFG);

    SD24BCTL1    &= ~(SD24GRP0SC | SD24GRP1SC | SD24GRP2SC | SD24GRP3SC);                                             /*! Turn off all group conversions */
    SD24BCTL0    &= ~((SD24DIV4 | SD24DIV3 | SD24DIV2 | SD24DIV1 | SD24DIV0) | SD24PDIV_7 | SD24SSEL_3 | SD24REFS);   /*! clear all SD24_B configurations */
    SD24BCTL0    |= (param->clockSourceSelect  |                                                                      /*! configure the SD24_B by new parameters */
                     param->clockPreDivider    |
                     param->clockDivider       |
                     param->referenceSelect);
}


void SD24_voidInitConverter(TstSD24_B_initConverterParam* param)
{
    u16 address = SD24_BASE + (OFS_SD24BCCTL0 + (param->converter * 0x08));             /*! Getting correct SD24BCCTLx register */
    HWREG16(address) &= ~(SD24ALGN | SD24SNGL | SD24DF_1 | SD24DF_0 | SD24SCS__GROUP3);  /*! Clearing previous settings for configuration */
    HWREG16(address) |= (param->alignment | param->startSelect |
                          param->dataFormat | (((u16) param->conversionMode) << 8));
    address = SD24_BASE + (OFS_SD24BINCTL0 + (param->converter * 0x08));                 /*!  Getting correct SDBINTCTLx register  */
    HWREG16(address) &= ~(SD24GAIN_128 | SD24INTDLY_3);                                  /*! Clearing previous settings for configuration */
    HWREG16(address) |= (param->gain | param->sampleDelay);
    address = SD24_BASE + (OFS_SD24BOSR0 + (param->converter * 0x08));                   /*! Getting correct SDBOSRx register */
    HWREG16(address) &= ~(OSR10 | OSR9 | OSR8 | OSR7 | OSR6 | OSR5 | OSR4 |              /*! Clearing previous settings for configuration */
                          OSR3 | OSR2 | OSR1 | OSR0);
    HWREG16(address) |= param->oversampleRatio;

}


void SD24_voidStartGroupConversion(u8 copy_u8group)
{
    switch(copy_u8group)
    {
    case SD24_B_GROUP0:
      HWREG16(SD24_BASE + OFS_SD24BCTL1) |= SD24GRP0SC;
      break;
    case SD24_B_GROUP1:
      HWREG16(SD24_BASE + OFS_SD24BCTL1) |= SD24GRP1SC;
      break;
    case SD24_B_GROUP2:
      HWREG16(SD24_BASE + OFS_SD24BCTL1) |= SD24GRP2SC;
      break;
    case SD24_B_GROUP3:
      HWREG16(SD24_BASE + OFS_SD24BCTL1) |= SD24GRP3SC;
      break;
    }
}


void SD24_voidStopGroupConversion(u8 copy_u8group)
{
    switch(copy_u8group)
    {
    case SD24_B_GROUP0:
      HWREG16(SD24_BASE + OFS_SD24BCTL1) &= ~(SD24GRP0SC);
      break;
    case SD24_B_GROUP1:
      HWREG16(SD24_BASE + OFS_SD24BCTL1) &= ~(SD24GRP1SC);
      break;
    case SD24_B_GROUP2:
      HWREG16(SD24_BASE + OFS_SD24BCTL1) &= ~(SD24GRP2SC);
      break;
    case SD24_B_GROUP3:
      HWREG16(SD24_BASE + OFS_SD24BCTL1) &= ~(SD24GRP3SC);
      break;
    }
}


void SD24_voidStartConverterConversion(u8 copy_u8converter)
{
     u16 address = SD24_BASE + (OFS_SD24BCCTL0 + (copy_u8converter * 0x08));
//     HWREG16(address) &= ~(SD24SCS_7);                                  /*! Clearing trigger generation select */
     HWREG16(address) |= SD24SC;                                        /*! Setting SD24SC bit to start conversion */
}


void SD24_voidStopConverterConversion(u8 copy_u8converter)
{
     u16 address = SD24_BASE + (OFS_SD24BCCTL0 + (copy_u8converter * 0x08));
//     HWREG16(address) &= ~(SD24SCS_7);                                     /*! Clearing trigger generation select */
     HWREG16(address) &= ~(SD24SC);                                        /*! Setting SD24SC bit to start conversion */
}


void SD24_voidSetGain(u8 copy_u8converter , u8 copy_u8gain )
{
    u16 address = SD24_BASE + (OFS_SD24BINCTL0 + (copy_u8converter * 0x08));
//    HWREG16(address) &= ~(SD24GAIN_128);                                /*! Clear previous settings */
    HWREG16(address) |= copy_u8gain;
}

s32 SD24_u32GetChannelResultSynch(u8 Copy_u8Converter)
{
    u32 Local_u32Return = 0  ;
    u16 Local_u16MemoryAddress =  SD24_BASE + (OFS_SD24BMEML0 + (Copy_u8Converter * 0x04)); /* calculate the address of the memory register to the corresponding converter*/
    SD24_voidStartConverterConversion(Copy_u8Converter);        /* start the conversion of the channel */
    while( ( SD24BIFG & ( 1 << Copy_u8Converter ) ) == 0 );     /* poll until the conversion is done */
    SD24BIFG &= ~(1 << Copy_u8Converter);
    SD24_voidStopConverterConversion(Copy_u8Converter);
    Local_u32Return = HWREG32(Local_u16MemoryAddress);          /* get the conversion result and return it  */
    return Local_u32Return ;
}

u32 SD24_u32GetChannelResult(u8 Copy_u8Converter)
{
    u32 Local_u32Return = 0  ;
    u16 Local_u16MemoryAddress =  SD24_BASE + (OFS_SD24BMEML0 + (Copy_u8Converter * 0x04)); /* calculate the address of */
    while( ( SD24BIFG & ( 1 << Copy_u8Converter ) ) == 0 );     /* poll until the conversion is done */
    Local_u32Return = HWREG32(Local_u16MemoryAddress);          /* get the conversion result and return it  */
    SD24BIFG &= ~(1 << Copy_u8Converter);
    return Local_u32Return ;
}
void SD24_voidEnableCalibrationMode(void)
{
    SD24BCCTL0 |= SD24CAL ;         /*  Set Calibration Bit which shorts the input to channel 0 */
    SD24BCCTL1 |= SD24CAL ;         /*  Set Calibration Bit which shorts the input to channel 1 */
    SD24BCCTL2 |= SD24CAL ;         /*  Set Calibration Bit which shorts the input to channel 2 */
    SD24BCCTL3 |= SD24CAL ;         /*  Set Calibration Bit which shorts the input to channel 3 */
#if defined (__MSP430F67791A__)
    SD24BCCTL4 |= SD24CAL ;         /*  Set Calibration Bit which shorts the input to channel 4 */
    SD24BCCTL5 |= SD24CAL ;         /*  Set Calibration Bit which shorts the input to channel 5 */
    SD24BCCTL6 |= SD24CAL ;         /*  Set Calibration Bit which shorts the input to channel 6 */
#endif
}

void SD24_voidDisableCalibrationMode(void)
{
    SD24BCCTL0 &= ~SD24CAL ;        /* Clear the calibration bit on converter 0 */
    SD24BCCTL1 &= ~SD24CAL ;        /* Clear the calibration bit on converter 1 */
    SD24BCCTL2 &= ~SD24CAL ;        /* Clear the calibration bit on converter 2 */
    SD24BCCTL3 &= ~SD24CAL ;        /* Clear the calibration bit on converter 3 */
#if defined (__MSP430F67791A__)
    SD24BCCTL4 &= ~SD24CAL ;        /* Clear the calibration bit on converter 4 */
    SD24BCCTL5 &= ~SD24CAL ;        /* Clear the calibration bit on converter 5 */
    SD24BCCTL6 &= ~SD24CAL ;        /* Clear the calibration bit on converter 6 */
#endif


}

void SD24_voidEnableInterrupt(u8 copy_u8converter,u16 copy_u16mask)
{
    SD24BIE |= (copy_u16mask << copy_u8converter);
}


void SD24_voidDisableInterrupt(u8 copy_u8converter,u16 copy_u16mask)
{
    SD24BIE &= ~(copy_u16mask << copy_u8converter);
}


void SD24_voidConfigureDMATrigger(u16 copy_u16DMATrigger)
{
    SD24BCTL1 &= ~(SD24DMA3 | SD24DMA2 |SD24DMA1 | SD24DMA0);

    SD24BCTL1 |= copy_u16DMATrigger;
}

void SD24_voidClearInterrupt(u8 Copy_u8Channel)
{
    SD24BIFG &= ~(1<<Copy_u8Channel);
}


/************************************ Interrupt Section ********************************/
void SD24_voidSetCallBack(void(*Copy_FPtr)(u8,s32,u8))
{
    SD24_INTERRUPT_PTR = Copy_FPtr ;
}


ISR(SD24B_VECTOR,SD24_B_iHandler)
{
    switch ( __even_in_range(SD24BIV,
#if defined (__MSP430F67791A__)
            SD24BIV_SD24IFG6) ) // change it in case of 7 channels
#else
            SD24BIV_SD24IFG3) )
#endif
    {
        case SD24BIV_NONE:
            break;

        case SD24BIV_SD24IFG0:
            //SD24_voidStopConverterConversion(SD24_B_CONVERTER_0);
            /*will cause a problem due to gain changing*/
            SD24_INTERRUPT_PTR(SD24_B_CONVERTER_0,
                               (*((s32*)0x850)),
                    (SD24BINCTL0&SD24GAIN_128) );
            SD24BIFG &= ~SD24IFG0;
            break;

        case SD24BIV_SD24IFG1:
            //SD24_voidStopConverterConversion(SD24_B_CONVERTER_1);
            SD24_INTERRUPT_PTR(SD24_B_CONVERTER_1,
                               *((s32*)(&SD24BMEML1)),
                    (SD24BINCTL1&SD24GAIN_128));
//            SD24BIFG &= ~SD24IFG1;
            break;

        case SD24BIV_SD24IFG2:
            //SD24_voidStopConverterConversion(SD24_B_CONVERTER_2);
            SD24_INTERRUPT_PTR(SD24_B_CONVERTER_2,
                               *((s32*)(&SD24BMEML2)),
                               (SD24BINCTL2&SD24GAIN_128));
//            SD24BIFG &= ~SD24IFG2;
            break;

        case SD24BIV_SD24IFG3:
            //SD24_voidStopConverterConversion(SD24_B_CONVERTER_3);
            SD24_INTERRUPT_PTR(SD24_B_CONVERTER_3,
                               *((s32*)(&SD24BMEML3)),
                               (SD24BINCTL3&SD24GAIN_128));
//            SD24BIFG &= ~SD24IFG3;
            break;
#if defined (__MSP430F67791A__)
        case SD24BIV_SD24IFG4:
            //SD24_voidStopConverterConversion(SD24_B_CONVERTER_4);
            SD24_INTERRUPT_PTR(SD24_B_CONVERTER_4,
                               *((s32*)(&SD24BMEML4)),
                               (SD24BINCTL4&SD24GAIN_128));
//            SD24BIFG &= ~SD24IFG4;
            break;

        case SD24BIV_SD24IFG5:
            //SD24_voidStopConverterConversion(SD24_B_CONVERTER_5);
            SD24_INTERRUPT_PTR(SD24_B_CONVERTER_5,
                               *((s32*)(&SD24BMEML5)),
                               (SD24BINCTL5&SD24GAIN_128));
//            SD24BIFG &= ~SD24IFG5;
            break;

        case SD24BIV_SD24IFG6:
            //SD24_voidStopConverterConversion(SD24_B_CONVERTER_6);
            SD24_INTERRUPT_PTR(SD24_B_CONVERTER_6,
                               *((s32*)(&SD24BMEML6)),
                               (SD24BINCTL6&SD24GAIN_128));
//            SD24BIFG &= ~SD24IFG6;
            break;
#endif
        case SD24BIV_SD24OVIFG:
            break;

        case SD24BIV_SD24TRGIFG:
            break;


    }
}



