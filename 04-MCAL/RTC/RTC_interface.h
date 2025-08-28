/***************************************************************************/
/*  Author   :   Abdellatif_Hijazi                                         */
/*  Date     :   26 JAN 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/
#ifndef _MCAL_RTC_RTC_INTERFACE_H_
#define _MCAL_RTC_RTC_INTERFACE_H_


typedef struct
{
    u8 SEC          ;
    u8 MIN          ;
    u8 HOUR         ;
}time;

typedef struct
{
    u8 DayOfWeek    ;
    u8 DayOfMonth   ;
    u8 Month        ;
    u16 Year        ;
}date;

typedef struct
{

    u8 SEC          ;
    u8 MIN          ;
    u8 HOUR         ;
    u8 DayOfWeek    ;
    u8 DayOfMonth   ;
    u8 Month        ;
    u16 Year        ;

}Calendar;


/*Arguments passed to the function set event */
#define    RTC_EVENT_MINUTE_CHANGE      0X00        /* generate an event each minute */
#define    RTC_EVENT_HOUR_CHANGE        0X01        /* generate an event each hour */
#define    RTC_EVENT_MIDNIGHT           0X02        /* generate an event each day at 00:00 */
#define    RTC_EVENT_NOON               0x03        /* generate an event each day at 12:00 */


#define RTC_TIME_EVENT_INTERRUPT                                     RTCTEVIE
#define RTC_CLOCK_ALARM_INTERRUPT                                      RTCAIE
#define RTC_CLOCK_READ_READY_INTERRUPT                               RTCRDYIE

#define RTC_ALARM_OFF                   0x80


/*Arguments passed to the call back function*/
#define     RTC_READY_CALLBACK      0
#define     RTC_EVENT_CALLBACK      1
#define     RTC_ALARM_CALLBACK      2



void RTC_voidInit(Calendar* Copy_PtrCalender);

void RTC_voidGetTime(time* Copy_ptrCalendar);

void RTC_voidSetTime(time* Copy_ptrCalendar);

void RTC_voidGetDate(date* Copy_ptrCalendar);

void RTC_voidGetDateTime(Calendar* Copy_ptrCalendar);

void RTC_voidSetDateTime(Calendar* Copy_ptrCalendar);

void RTC_voidSetDate(date* Copy_ptrCalendar);

void RTC_voidSetAlarm(Calendar* Copy_ptrCalendar);

void RTC_voidSetEvent(u8 Copy_u8Event);

void RTC_voidEnableInterrupt(u8 Copy_u8InterruptMask);

void RTC_voidDisableInterrupt(u8 Copy_u8InterruptMask);

u16  RTC_voidConvertBCDToBinary (u16 Copu_u16valueToConvert);

u16  RTC_voidConvertBinaryToBCD (u16 Copu_u16valueToConvert);

void RTC_voidSetCallBack(u8 Copy_u8CallBack,void(*Copy_Fptr)(void));






#endif /* 04_MCAL_RTC_RTC_INTERFACE_H_ */
