/***************************************************************************/
/*  Author   :   Abdellatif_Hijazi                                         */
/*  Date     :   26 JAN 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/


/*Including Libraries*/
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include    <msp430.h>


/*including own driver libraries*/
#include    "RTC_interface.h"
#include    "RTC_private.h"
#include    "RTC_config.h"



void RTC_voidInit(Calendar* Copy_PtrCalender)
{
    /*writing the key to access the registers of RTC*/
    RTC_REGISTERS->RTC_RTCKEY      =  RTC_KEY_H   ;
    /*Hold the operation of the RTC*/
    RTC_REGISTERS->RTC_RTCCTL1     |=  RTCHOLD   ;
    /*Remove the previous format of the RTC*/
    RTC_REGISTERS->RTC_RTCCTL1     &= ~RTCBCD    ;
    /*Configure the mode of format of RTC */
    //RTC_REGISTERS->RTC_RTCCTL1 |=RTC_FORMAT;
    RTCCTL1 |=RTC_FORMAT;
    /*Enable the mode of the calendar */
    RTC_REGISTERS->RTC_RTCCTL1     |= RTCMODE   ;
    if(Copy_PtrCalender != NULLPTR)
    {
        /*Assign the second passed to the function to the register*/
        RTC_REGISTERS->RTC_RTCSEC       =  Copy_PtrCalender->SEC ;
        /*Assign the Minutes passed to the function to the register*/
        RTC_REGISTERS->RTC_RTCMIN       =  Copy_PtrCalender->MIN ;
        /*Assign the Hours passed to the function to the register*/
        RTC_REGISTERS->RTC_RTCHOUR      =  Copy_PtrCalender->HOUR ;
        /*Assign the Day of the week passed to the function to the register*/
        RTC_REGISTERS->RTC_RTCDOW       =  Copy_PtrCalender->DayOfWeek ;
        /*Assign the Day of the month passed to the function to the register*/
        RTC_REGISTERS->RTC_RTCDAY       =  Copy_PtrCalender->DayOfMonth ;
        /*Assign the month to the month register */
        RTC_REGISTERS->RTC_RTCMON       =  Copy_PtrCalender->Month;
        /*Assign the year passed to the function to the register*/
        RTC_REGISTERS->RTC_RTCYEAR     =  Copy_PtrCalender->Year ;
    }
    /*Run the RTC operation */
    RTC_REGISTERS->RTC_RTCCTL1     &=  ~RTCHOLD   ;
    /*writing a wrong password to the RTC to lock it */
    RTC_REGISTERS->RTC_RTCKEY      =  RTC_WRONG_KEY   ;
}

void RTC_voidGetTime(time* Copy_ptrCalendar)
{
    /*Assign the registers of the Time to the pointer of the calendar*/
    Copy_ptrCalendar->SEC = RTC_REGISTERS->RTC_RTCSEC;
    Copy_ptrCalendar->MIN = RTC_REGISTERS->RTC_RTCMIN;
    Copy_ptrCalendar->HOUR = RTC_REGISTERS->RTC_RTCHOUR;
}
void RTC_voidSetDateTime(Calendar* Copy_ptrCalendar)
{
    /*writing the key to access the registers of RTC*/
    RTC_REGISTERS->RTC_RTCKEY      =  RTC_KEY_H   ;
    /*Hold the function of the RTC*/
    RTC_REGISTERS->RTC_RTCCTL1|=  RTCHOLD   ;
    /*Assign the Time to the Registers*/
    RTC_REGISTERS->RTC_RTCSEC  = Copy_ptrCalendar->SEC;
    RTC_REGISTERS->RTC_RTCMIN  = Copy_ptrCalendar->MIN ;
    RTC_REGISTERS->RTC_RTCHOUR = Copy_ptrCalendar->HOUR;
    RTC_REGISTERS->RTC_RTCDOW  =  Copy_ptrCalendar->DayOfWeek  ;
    RTC_REGISTERS->RTC_RTCDAY  =  Copy_ptrCalendar->DayOfMonth ;
    RTC_REGISTERS->RTC_RTCMON  =  Copy_ptrCalendar->Month      ;
    RTC_REGISTERS->RTC_RTCYEAR=  Copy_ptrCalendar->Year       ;
    /*Run the RTC*/
    RTC_REGISTERS->RTC_RTCCTL1 &=  ~RTCHOLD   ;
    /*writing a wrong password to the RTC to lock it */
    RTC_REGISTERS->RTC_RTCKEY      =  RTC_WRONG_KEY   ;
}
void RTC_voidSetTime(time* Copy_ptrCalendar)
{
    /*Hold the function of the RTC*/
    RTC_REGISTERS->RTC_RTCCTL1|=  RTCHOLD   ;
    /*Assign the Time to the Registers*/
    RTC_REGISTERS->RTC_RTCSEC  = Copy_ptrCalendar->SEC;
    RTC_REGISTERS->RTC_RTCMIN  = Copy_ptrCalendar->MIN ;
    RTC_REGISTERS->RTC_RTCHOUR = Copy_ptrCalendar->HOUR;
    /*Run the RTC*/
    RTC_REGISTERS->RTC_RTCCTL1 &=  ~RTCHOLD   ;
}
void RTC_voidGetDate(date* Copy_ptrCalendar)
{
    /*Assign the registers of the Date to the pointer of the calendar*/
    Copy_ptrCalendar->DayOfWeek   = RTC_REGISTERS->RTC_RTCDOW ;
    Copy_ptrCalendar->DayOfMonth  = RTC_REGISTERS->RTC_RTCDAY ;
    Copy_ptrCalendar->Month       = RTC_REGISTERS->RTC_RTCMON ;
    Copy_ptrCalendar->Year        = RTC_REGISTERS->RTC_RTCYEAR;
}

void RTC_voidGetDateTime(Calendar* Copy_ptrCalendar)
{
    /*Assign the registers of the Date to the pointer of the calendar*/
       Copy_ptrCalendar->DayOfWeek   = RTC_REGISTERS->RTC_RTCDOW ;
       Copy_ptrCalendar->DayOfMonth  = RTC_REGISTERS->RTC_RTCDAY ;
       Copy_ptrCalendar->Month       = RTC_REGISTERS->RTC_RTCMON ;
       Copy_ptrCalendar->Year        = RTC_REGISTERS->RTC_RTCYEAR;
       /*Assign the registers of the Time to the pointer of the calendar*/
       Copy_ptrCalendar->SEC = RTC_REGISTERS->RTC_RTCSEC;
       Copy_ptrCalendar->MIN = RTC_REGISTERS->RTC_RTCMIN;
       Copy_ptrCalendar->HOUR = RTC_REGISTERS->RTC_RTCHOUR;
}
void RTC_voidSetDate(date* Copy_ptrCalendar)
{
    /*Hold the function of the RTC*/
    RTC_REGISTERS->RTC_RTCCTL1|=  RTCHOLD   ;
    /*Assign the Date to the Registers */
    RTC_REGISTERS->RTC_RTCDOW  =  Copy_ptrCalendar->DayOfWeek  ;
    RTC_REGISTERS->RTC_RTCDAY  =  Copy_ptrCalendar->DayOfMonth ;
    RTC_REGISTERS->RTC_RTCMON  =  Copy_ptrCalendar->Month      ;
    RTC_REGISTERS->RTC_RTCYEAR =  Copy_ptrCalendar->Year       ;
    /*Run the RTC*/
    RTC_REGISTERS->RTC_RTCCTL1 &=  ~RTCHOLD   ;
}

void RTC_voidSetAlarm(Calendar* Copy_ptrCalendar)
{
    /*the value passed to the function is XORed with the 0x80 as the enable bit
     * of the alarm is the LSB bit in each register so if the alarm is disabled
     * you should pass the the value og0x80 and with XOR operation the enable bit is removed .
     * */

    /*Assign the value passed to the function to the alarm registers
     * (Alarm registers aren't key protected)*/
    RTC_REGISTERS->RTC_RTCAMIN  = Copy_ptrCalendar->MIN         ^ RTC_ALARM_OFF ;
    RTC_REGISTERS->RTC_RTCAHOUR = Copy_ptrCalendar->HOUR        ^ RTC_ALARM_OFF ;
    RTC_REGISTERS->RTC_RTCADOW  = Copy_ptrCalendar->DayOfWeek   ^ RTC_ALARM_OFF ;
    RTC_REGISTERS->RTC_RTCADAY  = Copy_ptrCalendar->DayOfMonth  ^ RTC_ALARM_OFF ;
}

void RTC_voidSetEvent(u8 Copy_u8Event)
{
    /*writing the key to access the registers of RTC*/
    RTC_REGISTERS->RTC_RTCKEY   =  RTC_KEY_H   ;
    /*Clear previous selection*/
    RTC_REGISTERS->RTC_RTCCTL1 &=~RTC_EVENT_NOON;
    /*Assign the new event*/
    RTC_REGISTERS->RTC_RTCCTL1 |= Copy_u8Event;
    /*writing a wrong password to the RTC to lock it */
    RTC_REGISTERS->RTC_RTCKEY      =  RTC_WRONG_KEY   ;
}

void RTC_voidEnableInterrupt(u8 Copy_u8InterruptMask)
{
    /*writing the key to access the registers of RTC*/
    RTC_REGISTERS->RTC_RTCKEY     =  RTC_KEY_H   ;
    /*Enable the corresponding interrupt */
    RTC_REGISTERS->RTC_RTCCTL0_L |= Copy_u8InterruptMask;
    /*writing a wrong password to the RTC to lock it */
    RTC_REGISTERS->RTC_RTCKEY      =  RTC_WRONG_KEY   ;
}

void RTC_voidDisableInterrupt(u8 Copy_u8InterruptMask)
{
    /*writing the key to access the registers of RTC*/
    RTC_REGISTERS->RTC_RTCKEY     =  RTC_KEY_H   ;
    /*Enable the corresponding interrupt */
    RTC_REGISTERS->RTC_RTCCTL0_L &= ~Copy_u8InterruptMask;
    /*writing a wrong password to the RTC to lock it */
    RTC_REGISTERS->RTC_RTCKEY     = RTC_WRONG_KEY   ;
}
u16 RTC_voidConvertBCDToBinary (u16 Copu_u16valueToConvert)
{
    RTC_REGISTERS->RTC_BCD2BIN = Copu_u16valueToConvert;
    return ( RTC_REGISTERS->RTC_BCD2BIN );
}

u16 RTC_voidConvertBinaryToBCD (u16 Copu_u16valueToConvert)
{
    RTC_REGISTERS->RTC_BIN2BCD = Copu_u16valueToConvert;
    return ( RTC_REGISTERS->RTC_BIN2BCD );
}

/***************************Interrupts****************************/
void RTC_voidSetCallBack(u8 Copy_u8CallBack,void(*Copy_Fptr)(void))
{
    RTC_FPTR[Copy_u8CallBack]=Copy_Fptr;
}

ISR(RTC_VECTOR,RTC_Handler)
{
    switch(__even_in_range(RTCIV,RTCIV_RT1PSIFG))
    {
        case RTCIV_NONE      :
            break;
        case RTCIV_RTCOFIFG  :
            break;
        case RTCIV_RTCCAPIFG :
            break;
        case RTCIV_RTCRDYIFG :
            RTC_FPTR[RTC_READY_CALLBACK]();
            break;
        case RTCIV_RTCTEVIFG :
            RTC_FPTR[RTC_EVENT_CALLBACK]();
            break;
        case RTCIV_RTCAIFG   :
            RTC_FPTR[RTC_ALARM_CALLBACK]();
            break;
        case RTCIV_RT0PSIFG  :
            break;
        case RTCIV_RT1PSIFG  :
            break;
        default :
            break;
    }
}

