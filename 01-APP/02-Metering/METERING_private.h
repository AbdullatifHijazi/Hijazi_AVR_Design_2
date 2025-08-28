/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   11 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _APP_02_METERING_METERING_PRIVATE_H_
#define _APP_02_METERING_METERING_PRIVATE_H_

#define     AVERAGE_IS_READY    0
#define     AVERAGE_NOT_READY   1

#define     CHANNELS_CALIBRATED         0x02
#define     CHANNELS_NOT_CALIBRATED     0x01



SD24_t Metering_Average;

SD24_t Metering_LiveReading;

SD24_t Metering_Receiver;

SD24_Gain_t Metering_Gains;

typedef struct
{
    struct
    {
        s8 Max;
        s8 Min;
    }Average;

    s16 Offset;
}Offset_t;

Offset_t Metering_Offsets[SD24_NO_CHANNELS];
typedef struct
{
    u8 Calbrating   :2  ;
    u8 CheckBattery :1  ;
    u8 Res          :6  ;

}MeteringStatus;

MeteringStatus MetStatus;

SWTIMER_Type ConversionTimer;
//TimerHandle_t ConverionTimer ;
u8 RunningConverter ;

u8 AvergingRate;

u8 CalibratingRate;

u16 SupplyVoltage;

u16 BatteryVoltage;



FSM_STATE(MET_IDLE);

FSM_STATE(MET_ACTIVE);

static void METERING_voidADCHandler(u16 Copy_u16ADCReading,u8 Copy_u8Channel);

static void METERING_voidDMAHandler(void);

static void METERING_voidStartConversion(/*TimerHandle_t timer*/);

static void METERING_voidSD24Handler(u8 Copy_u8Converter,s32 Copy_s32SD24Reading,u8 Copy_u8Gain);

static u8 METERING_voidAvergeReadings(void);

static void METERING_voidCheckGain(s32 Copy_s32SD24Reading,u8 Copy_u8Converter);

static void METERING_voidCalibrateCurrent(void);

#endif /* 01_APP_02_METERING_METERING_PRIVATE_H_ */
