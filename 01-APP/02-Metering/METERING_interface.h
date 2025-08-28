/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   11 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _APP_02_METERING_METERING_INTERFACE_H_
#define _APP_02_METERING_METERING_INTERFACE_H_


#define     EV_RTC_MIN              EVENT(SYSTEM,2)
#define     EV_RTC_SEC              EVENT(SYSTEM,3)


#define     EV_SD_NEW_READING       EVENT(USER,1)
#define     EV_SUPPLY_READING       EVENT(USER,2)
#define     EV_BATTERY_READING      EVENT(USER,3)
#define     EV_GO_IDLE              EVENT(USER,4)
#define     EV_STOP                 EVENT(USER,5)
#define     EV_CALIBRATE            EVENT(USER,6)

machine_t Metering;

void METERING_voidInit(void);

s32 METERING_voidGetChannelAverage(u8 Copy_u8Channel);

s32* METERING_voidGetAllChannelsAverage(void);

u16 METERING_voidGetSupplyVoltage(void);

u16 METERING_u16GetBurdenValue(u8 Copy_u8Channel);

s16 METERING_s32GetOffsetValue(u8 Copy_u8Channel);


#endif /* 01_APP_02_METERING_METERING_INTERFACE_H_ */
