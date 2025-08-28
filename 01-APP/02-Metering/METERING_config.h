/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   11 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _APP_02_METERING_METERING_CONFIG_H_
#define _APP_02_METERING_METERING_CONFIG_H_

#undef     METERING_BY_DMA


#define     METERING_PRIORITY       4
#define     METERING_STACK_DEPTH    350

#define     ADC_SUPPLY_BATTRY       ADC10_CH3
#define     ADC_METER_SUPPLY        ADC10_CH5

#define     BATTERY_LOW_LIMIT       370

#define     AVERGING_RATE           32
#define     CALIBRATING_RATE        8
#define     POSITIVE_LIMIT          5
#define     NEGATIVE_LIMIT          (s32)-5

#define     ADC_SUPPLY_BATTERY_VOLTAGE_DIVIDER      2
#define     ADC_METER_SUPPLY_VOLTAGE_DIVIDER        2

#define     SD24_CHANNEL_1_BURDEN                   100
#define     SD24_CHANNEL_2_BURDEN                   450
#define     SD24_CHANNEL_3_BURDEN                   450
#define     SD24_CHANNEL_4_BURDEN                   450
#define     SD24_CHANNEL_5_BURDEN                   450
#define     SD24_CHANNEL_6_BURDEN                   450
#define     SD24_CHANNEL_7_BURDEN                   450

#define     METERING_GAIN_8_LIMIT                   10000

#define     METERING_USE_CURRENT_OFFSET             1


#endif /* 01_APP_02_METERING_METERING_CONFIG_H_ */
