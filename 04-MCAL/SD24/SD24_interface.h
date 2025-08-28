/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   5 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_SD24_SD24_INTERFACE_H_
#define _MCAL_SD24_SD24_INTERFACE_H_




//*****************************************************************************
//
// The following are values that can be passed to the clockSourceSelect
// parameter for functions: SD24_B_init(); the param parameter for functions:
// SD24_B_init().
//
//*****************************************************************************
#define SD24_B_CLOCKSOURCE_MCLK                                (SD24SSEL__MCLK)
#define SD24_B_CLOCKSOURCE_SMCLK                              (SD24SSEL__SMCLK)
#define SD24_B_CLOCKSOURCE_ACLK                                (SD24SSEL__ACLK)
#define SD24_B_CLOCKSOURCE_SD24CLK                          (SD24SSEL__SD24CLK)

//*****************************************************************************
//
// The following are values that can be passed to the referenceSelect parameter
// for functions: SD24_B_init(); the param parameter for functions:
// SD24_B_init().
//
//*****************************************************************************
#define SD24_B_REF_EXTERNAL                                              (0x00)
#define SD24_B_REF_INTERNAL                                          (SD24REFS)

//*****************************************************************************
//
// The following are values that can be passed to the clockPreDivider parameter
// for functions: SD24_B_init(); the param parameter for functions:
// SD24_B_init().
//
//*****************************************************************************
#define SD24_B_PRECLOCKDIVIDER_1                                   (SD24PDIV_0)
#define SD24_B_PRECLOCKDIVIDER_2                                   (SD24PDIV_1)
#define SD24_B_PRECLOCKDIVIDER_4                                   (SD24PDIV_2)
#define SD24_B_PRECLOCKDIVIDER_8                                   (SD24PDIV_3)
#define SD24_B_PRECLOCKDIVIDER_16                                  (SD24PDIV_4)
#define SD24_B_PRECLOCKDIVIDER_32                                  (SD24PDIV_5)
#define SD24_B_PRECLOCKDIVIDER_64                                  (SD24PDIV_6)
#define SD24_B_PRECLOCKDIVIDER_128                                 (SD24PDIV_7)

//*****************************************************************************
//
// The following are values that can be passed to the clockDivider parameter
// for functions: SD24_B_init(); the param parameter for functions:
// SD24_B_init().
//
//*****************************************************************************
#define SD24_B_CLOCKDIVIDER_1                                            (0x00)
#define SD24_B_CLOCKDIVIDER_2                                        (SD24DIV0)
#define SD24_B_CLOCKDIVIDER_3                                        (SD24DIV1)
#define SD24_B_CLOCKDIVIDER_4                             (SD24DIV1 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_5                                        (SD24DIV2)
#define SD24_B_CLOCKDIVIDER_6                             (SD24DIV2 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_7                             (SD24DIV2 | SD24DIV1)
#define SD24_B_CLOCKDIVIDER_8                  (SD24DIV2 | SD24DIV1 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_9                                        (SD24DIV3)
#define SD24_B_CLOCKDIVIDER_10                            (SD24DIV3 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_11                            (SD24DIV3 | SD24DIV1)
#define SD24_B_CLOCKDIVIDER_12                 (SD24DIV3 | SD24DIV1 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_13                            (SD24DIV3 | SD24DIV2)
#define SD24_B_CLOCKDIVIDER_14                 (SD24DIV3 | SD24DIV2 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_15                 (SD24DIV3 | SD24DIV2 | SD24DIV1)
#define SD24_B_CLOCKDIVIDER_16      (SD24DIV3 | SD24DIV2 | SD24DIV1 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_17                                       (SD24DIV4)
#define SD24_B_CLOCKDIVIDER_18                            (SD24DIV4 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_19                            (SD24DIV4 | SD24DIV1)
#define SD24_B_CLOCKDIVIDER_20                 (SD24DIV4 | SD24DIV1 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_21                            (SD24DIV4 | SD24DIV2)
#define SD24_B_CLOCKDIVIDER_22                 (SD24DIV4 | SD24DIV2 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_23                 (SD24DIV4 | SD24DIV2 | SD24DIV1)
#define SD24_B_CLOCKDIVIDER_24      (SD24DIV4 | SD24DIV2 | SD24DIV1 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_25                            (SD24DIV4 | SD24DIV3)
#define SD24_B_CLOCKDIVIDER_26                 (SD24DIV4 | SD24DIV3 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_27                 (SD24DIV4 | SD24DIV3 | SD24DIV1)
#define SD24_B_CLOCKDIVIDER_28      (SD24DIV4 | SD24DIV3 | SD24DIV1 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_29                 (SD24DIV4 | SD24DIV3 | SD24DIV2)
#define SD24_B_CLOCKDIVIDER_30      (SD24DIV4 | SD24DIV3 | SD24DIV2 | SD24DIV0)
#define SD24_B_CLOCKDIVIDER_31      (SD24DIV4 | SD24DIV3 | SD24DIV2 | SD24DIV1)
#define SD24_B_CLOCKDIVIDER_32                                                \
                         (SD24DIV4 | SD24DIV3 | SD24DIV2 | SD24DIV1 | SD24DIV0)

//*****************************************************************************
//
// The following are values that can be passed to the param parameter for
// functions: SD24_B_initConverter(), and SD24_B_initConverterAdvanced().
//
//*****************************************************************************
#define SD24_B_CONTINUOUS_MODE                                           (0x00)
#define SD24_B_SINGLE_MODE                                         (SD24SNGL_H)

//*****************************************************************************
//
// The following are values that can be passed to the converter parameter for
// functions: SD24_B_setConverterDataFormat(),
// SD24_B_startConverterConversion(), SD24_B_stopConverterConversion(),
// SD24_B_setInterruptDelay(), SD24_B_setConversionDelay(),
// SD24_B_setOversampling(), SD24_B_setGain(), SD24_B_getResults(),
// SD24_B_getHighWordResults(), SD24_B_enableInterrupt(),
// SD24_B_disableInterrupt(), SD24_B_clearInterrupt(), and
// SD24_B_getInterruptStatus(); the param parameter for functions:
// SD24_B_initConverter(), and SD24_B_initConverterAdvanced().
//
//*****************************************************************************
#define SD24_B_CONVERTER_0                                                    0
#define SD24_B_CONVERTER_1                                                    1
#define SD24_B_CONVERTER_2                                                    2
#define SD24_B_CONVERTER_3                                                    3
#define SD24_B_CONVERTER_4                                                    4
#define SD24_B_CONVERTER_5                                                    5
#define SD24_B_CONVERTER_6                                                    6
#define SD24_B_CONVERTER_7                                                    7

//*****************************************************************************
//
// The following are values that can be passed to the param parameter for
// functions: SD24_B_initConverter(), and SD24_B_initConverterAdvanced().
//
//*****************************************************************************
#define SD24_B_ALIGN_RIGHT                                               (0x00)
#define SD24_B_ALIGN_LEFT                                            (SD24ALGN)

//*****************************************************************************
//
// The following are values that can be passed to the param parameter for
// functions: SD24_B_initConverter(), and SD24_B_initConverterAdvanced().
//
//*****************************************************************************
#define SD24_B_CONVERSION_SELECT_SD24SC                       (SD24SCS__SD24SC)
#define SD24_B_CONVERSION_SELECT_EXT1                           (SD24SCS__EXT1)
#define SD24_B_CONVERSION_SELECT_EXT2                           (SD24SCS__EXT2)
#define SD24_B_CONVERSION_SELECT_EXT3                           (SD24SCS__EXT3)
#define SD24_B_CONVERSION_SELECT_GROUP0                       (SD24SCS__GROUP0)
#define SD24_B_CONVERSION_SELECT_GROUP1                       (SD24SCS__GROUP1)
#define SD24_B_CONVERSION_SELECT_GROUP2                       (SD24SCS__GROUP2)
#define SD24_B_CONVERSION_SELECT_GROUP3                       (SD24SCS__GROUP3)

//*****************************************************************************
//
// The following are values that can be passed to the oversampleRatio parameter
// for functions: SD24_B_setOversampling(); the param parameter for functions:
// SD24_B_initConverterAdvanced().
//
//*****************************************************************************
#define SD24_B_OVERSAMPLE_32                                          (OSR__32)
#define SD24_B_OVERSAMPLE_64                                          (OSR__64)
#define SD24_B_OVERSAMPLE_128                                        (OSR__128)
#define SD24_B_OVERSAMPLE_256                                        (OSR__256)
#define SD24_B_OVERSAMPLE_512                                        (OSR__512)
#define SD24_B_OVERSAMPLE_1024                                      (OSR__1024)

//*****************************************************************************
//
// The following are values that can be passed to the dataFormat parameter for
// functions: SD24_B_setConverterDataFormat(); the param parameter for
// functions: SD24_B_initConverterAdvanced().
//
//*****************************************************************************
#define SD24_B_DATA_FORMAT_BINARY                                    (SD24DF_0)
#define SD24_B_DATA_FORMAT_2COMPLEMENT                               (SD24DF_1)

//*****************************************************************************
//
// The following are values that can be passed to the gain parameter for
// functions: SD24_B_setGain(); the param parameter for functions:
// SD24_B_initConverterAdvanced().
//
//*****************************************************************************
#define SD24_B_GAIN_1                                              (SD24GAIN_1)
#define SD24_B_GAIN_2                                              (SD24GAIN_2)
#define SD24_B_GAIN_4                                              (SD24GAIN_4)
#define SD24_B_GAIN_8                                              (SD24GAIN_8)
#define SD24_B_GAIN_16                                            (SD24GAIN_16)
#define SD24_B_GAIN_32                                            (SD24GAIN_32)
#define SD24_B_GAIN_64                                            (SD24GAIN_64)
#define SD24_B_GAIN_128                                          (SD24GAIN_128)

//*****************************************************************************
//
// The following are values that can be passed to the sampleDelay parameter for
// functions: SD24_B_setInterruptDelay(); the param parameter for functions:
// SD24_B_initConverterAdvanced().
//
//*****************************************************************************
#define SD24_B_FOURTH_SAMPLE_INTERRUPT                           (SD24INTDLY_0)
#define SD24_B_THIRD_SAMPLE_INTERRUPT                            (SD24INTDLY_1)
#define SD24_B_SECOND_SAMPLE_INTERRUPT                           (SD24INTDLY_2)
#define SD24_B_FIRST_SAMPLE_INTERRUPT                            (SD24INTDLY_3)

//*****************************************************************************
//
// The following are values that can be passed to the group parameter for
// functions: SD24_B_startGroupConversion(), and SD24_B_stopGroupConversion().
//
//*****************************************************************************
#define SD24_B_GROUP0                                                         0
#define SD24_B_GROUP1                                                         1
#define SD24_B_GROUP2                                                         2
#define SD24_B_GROUP3                                                         3

//*****************************************************************************
//
// The following are values that can be passed to the interruptFlag parameter
// for functions: SD24_B_configureDMATrigger().
//
//*****************************************************************************
#define SD24_B_DMA_TRIGGER_IFG0                                     (SD24DMA_0)
#define SD24_B_DMA_TRIGGER_IFG1                                     (SD24DMA_1)
#define SD24_B_DMA_TRIGGER_IFG2                                     (SD24DMA_2)
#define SD24_B_DMA_TRIGGER_IFG3                                     (SD24DMA_3)
#define SD24_B_DMA_TRIGGER_IFG4                                     (SD24DMA_4)
#define SD24_B_DMA_TRIGGER_IFG5                                     (SD24DMA_5)
#define SD24_B_DMA_TRIGGER_IFG6                                     (SD24DMA_6)
#define SD24_B_DMA_TRIGGER_IFG7                                     (SD24DMA_7)
#define SD24_B_DMA_TRIGGER_TRGIFG                                   (SD24DMA_8)

//*****************************************************************************
//
// The following are values that can be passed to the mask parameter for
// functions: SD24_B_enableInterrupt(), SD24_B_disableInterrupt(),
// SD24_B_clearInterrupt(), and SD24_B_getInterruptStatus() as well as returned
// by the SD24_B_getInterruptStatus() function.
//
//*****************************************************************************
#define SD24_B_CONVERTER_INTERRUPT                                      SD24IE0
#define SD24_B_CONVERTER_OVERFLOW_INTERRUPT                           SD24OVIE0

//*****************************************************************************

typedef struct
{
  //! Selects the clock that will be used as the SD24_B core
  //! \n Valid values are:
  //! - \b SD24_B_CLOCKSOURCE_MCLK [Default]
  //! - \b SD24_B_CLOCKSOURCE_SMCLK
  //! - \b SD24_B_CLOCKSOURCE_ACLK
  //! - \b SD24_B_CLOCKSOURCE_SD24CLK
  u16 clockSourceSelect;
  //! Selects the amount that the clock will be predivided
  //! \n Valid values are:
  //! - \b SD24_B_PRECLOCKDIVIDER_1 [Default]
  //! - \b SD24_B_PRECLOCKDIVIDER_2
  //! - \b SD24_B_PRECLOCKDIVIDER_4
  //! - \b SD24_B_PRECLOCKDIVIDER_8
  //! - \b SD24_B_PRECLOCKDIVIDER_16
  //! - \b SD24_B_PRECLOCKDIVIDER_32
  //! - \b SD24_B_PRECLOCKDIVIDER_64
  //! - \b SD24_B_PRECLOCKDIVIDER_128
  u16 clockPreDivider;
  //! Selects the amount that the clock will be divided.
  //! \n Valid values are:
  //! - \b SD24_B_CLOCKDIVIDER_1 [Default]
  //! - \b SD24_B_CLOCKDIVIDER_2
  //! - \b SD24_B_CLOCKDIVIDER_3
  //! - \b SD24_B_CLOCKDIVIDER_4
  //! - \b SD24_B_CLOCKDIVIDER_5
  //! - \b SD24_B_CLOCKDIVIDER_6
  //! - \b SD24_B_CLOCKDIVIDER_7
  //! - \b SD24_B_CLOCKDIVIDER_8
  //! - \b SD24_B_CLOCKDIVIDER_9
  //! - \b SD24_B_CLOCKDIVIDER_10
  //! - \b SD24_B_CLOCKDIVIDER_11
  //! - \b SD24_B_CLOCKDIVIDER_12
  //! - \b SD24_B_CLOCKDIVIDER_13
  //! - \b SD24_B_CLOCKDIVIDER_14
  //! - \b SD24_B_CLOCKDIVIDER_15
  //! - \b SD24_B_CLOCKDIVIDER_16
  //! - \b SD24_B_CLOCKDIVIDER_17
  //! - \b SD24_B_CLOCKDIVIDER_18
  //! - \b SD24_B_CLOCKDIVIDER_19
  //! - \b SD24_B_CLOCKDIVIDER_20
  //! - \b SD24_B_CLOCKDIVIDER_21
  //! - \b SD24_B_CLOCKDIVIDER_22
  //! - \b SD24_B_CLOCKDIVIDER_23
  //! - \b SD24_B_CLOCKDIVIDER_24
  //! - \b SD24_B_CLOCKDIVIDER_25
  //! - \b SD24_B_CLOCKDIVIDER_26
  //! - \b SD24_B_CLOCKDIVIDER_27
  //! - \b SD24_B_CLOCKDIVIDER_28
  //! - \b SD24_B_CLOCKDIVIDER_29
  //! - \b SD24_B_CLOCKDIVIDER_30
  //! - \b SD24_B_CLOCKDIVIDER_31
  //! - \b SD24_B_CLOCKDIVIDER_32
  u16 clockDivider;
  //! Selects the reference source for the SD24_B core
  //! \n Valid values are:
  //! - \b SD24_B_REF_EXTERNAL [Default]
  //! - \b SD24_B_REF_INTERNAL
  u16 referenceSelect;
} TstSD24_B_initParam;

typedef struct
{
  //! Selects the converter that will be configured. Check datasheet for
  //! available converters on device.
  //! \n Valid values are:
  //! - \b SD24_B_CONVERTER_0
  //! - \b SD24_B_CONVERTER_1
  //! - \b SD24_B_CONVERTER_2
  //! - \b SD24_B_CONVERTER_3
  //! - \b SD24_B_CONVERTER_4
  //! - \b SD24_B_CONVERTER_5
  //! - \b SD24_B_CONVERTER_6
  //! - \b SD24_B_CONVERTER_7
  u8 converter;
  //! Selects how the data will be aligned in result
  //! \n Valid values are:
  //! - \b SD24_B_ALIGN_RIGHT [Default]
  //! - \b SD24_B_ALIGN_LEFT
  u8 alignment;
  //! Selects what will trigger the start of the converter
  //! \n Valid values are:
  //! - \b SD24_B_CONVERSION_SELECT_SD24SC [Default]
  //! - \b SD24_B_CONVERSION_SELECT_EXT1
  //! - \b SD24_B_CONVERSION_SELECT_EXT2
  //! - \b SD24_B_CONVERSION_SELECT_EXT3
  //! - \b SD24_B_CONVERSION_SELECT_GROUP0
  //! - \b SD24_B_CONVERSION_SELECT_GROUP1
  //! - \b SD24_B_CONVERSION_SELECT_GROUP2
  //! - \b SD24_B_CONVERSION_SELECT_GROUP3
  u8 startSelect;
  //! Determines whether the converter will do continuous samples or a single
  //! sample
  //! \n Valid values are:
  //! - \b SD24_B_CONTINUOUS_MODE [Default]
  //! - \b SD24_B_SINGLE_MODE
  u8 conversionMode;
  //! Selects how the data format of the results
  //! \n Valid values are:
  //! - \b SD24_B_DATA_FORMAT_BINARY [Default]
  //! - \b SD24_B_DATA_FORMAT_2COMPLEMENT
  u8 dataFormat;
  //! Selects the delay for the interrupt
  //! \n Valid values are:
  //! - \b SD24_B_FOURTH_SAMPLE_INTERRUPT [Default]
  //! - \b SD24_B_THIRD_SAMPLE_INTERRUPT
  //! - \b SD24_B_SECOND_SAMPLE_INTERRUPT
  //! - \b SD24_B_FIRST_SAMPLE_INTERRUPT
  u8 sampleDelay;
  //! Selects oversampling ratio for the converter
  //! \n Valid values are:
  //! - \b SD24_B_OVERSAMPLE_32
  //! - \b SD24_B_OVERSAMPLE_64
  //! - \b SD24_B_OVERSAMPLE_128
  //! - \b SD24_B_OVERSAMPLE_256
  //! - \b SD24_B_OVERSAMPLE_512
  //! - \b SD24_B_OVERSAMPLE_1024
  u8 oversampleRatio;
  //! Selects the gain for the converter
  //! \n Valid values are:
  //! - \b SD24_B_GAIN_1 [Default]
  //! - \b SD24_B_GAIN_2
  //! - \b SD24_B_GAIN_4
  //! - \b SD24_B_GAIN_8
  //! - \b SD24_B_GAIN_16
  //! - \b SD24_B_GAIN_32
  //! - \b SD24_B_GAIN_64
  //! - \b SD24_B_GAIN_128
  u8 gain;
} TstSD24_B_initConverterParam;


#if defined (__MSP430F67791A__)
#define     SD24_NO_CHANNELS        7
#else
#define     SD24_NO_CHANNELS        4
#endif

typedef union
{
    struct
    {
        s32 CH1 ;
        s32 CH2 ;
        s32 CH3 ;
        s32 CH4 ;
#if defined (__MSP430F67791A__)
        s32 CH5 ;
        s32 CH6 ;
        s32 CH7 ;
#endif
    }SD24;

    s32 SD24_CH[SD24_NO_CHANNELS];

}SD24_t;

typedef union
{
     struct
    {
        u8 CH1_Gain : 1 ;
        u8 CH2_Gain : 1 ;
        u8 CH3_Gain : 1 ;
        u8 CH4_Gain : 1 ;
        u8 CH5_Gain : 1 ;
        u8 CH6_Gain : 1 ;
        u8 CH7_Gain : 1 ;
    }Bit;
    u8 Word ;
}SD24_Gain_t;

#define     SD24_MERMORY_ADDRESS        0x0850

#define     SD24_VOLTAGE_REFERENCE      1160000

#define     SD24_RESOLUTION             16777216


void SD24_voidInitAllConverters(void);

void SD24_voidInitSD24_Core(TstSD24_B_initParam* param);

void SD24_voidInitConverter(TstSD24_B_initConverterParam* param);

void SD24_voidLoadOffsetValues(void) ;

void SD24_voidRemoveOffsets(SD24_t*Copy_ptrSD24Ch);

void SD24_voidStartGroupConversion(u8 copy_u8group);

void SD24_voidStopGroupConversion(u8 copy_u8group);

void SD24_voidStartConverterConversion(u8 copy_u8converter);

void SD24_voidStopConverterConversion(u8 copy_u8converter);

s32  SD24_u32GetChannelResultSynch(u8 Copy_u8Converter);

u32 SD24_u32GetChannelResult(u8 Copy_u8Converter);

void SD24_voidSetGain(u8 copy_u8converter, u8 copy_u8gain);

void SD24_voidEnableInterrupt(u8 copy_u8converter,u16 copy_u16mask);

void SD24_voidDisableInterrupt(u8 copy_u8converter,u16 copy_u16mask);

void SD24_voidConfigureDMATrigger(u16 copy_u16DMATrigger);

void SD24_voidEnableCalibrationMode(void);

void SD24_voidDisableCalibrationMode(void);

void SD24_voidClearInterrupt(u8 Copy_u8Channel);

void SD24_voidSetCallBack(void(*Copy_FPtr)(u8,s32,u8));

u8 SD24_u8GetChannelGain(u8 copy_u8converter);

void SD24_voidCalculateChannelCurrent(s32*Copy_ptrSD24Ch,u8 Copy_u8Channel);

void SD24_voidLoadBerdinsValues(u16 Copy_BerdinsArray[]);

#endif /* 04_MCAL_SD24_SD24_INTERFACE_H_ */
