/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   9 APRIL 2023                                              */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _SERVICES_SWT_SWT_INTERFACE_H_
#define _SERVICES_SWT_SWT_INTERFACE_H_

typedef struct
{
    u8 InstStatus : 2   ;
    u8 Mode : 1         ;
    u8 Res  : 5         ;

}TimerStatus;

typedef struct
{
    u16 IntialPeriod;
    u16 Period ;
    TimerStatus Status;
    void (*FuntionToBeExecuted)(void);

}SWT_Type;

typedef struct
{
    u64 RequiredCounts ;

}SWT_Count_t;

#define     __MIN(x)            x##000
#define     MIN(x)              (u16)__MIN(x)*6
#define     SECS(x)             (u16)x##00

#define     SWT_EMPTY           0x00
#define     SWT_OVERFLOW        0x01
#define     SWT_OCCUPIED        0x02

#define     SWT_QUEUE_FULL      0x00
#define     SWT_TIMER_INSERTED  0x01

#define     SWT_AUTORELOAD      0x01
#define     SWT_ONCE            0x00

void SWT_voidInit(void);

u8 SWT_u8Create(SWT_Type* Timer,u16 Period ,u8 Mode,void(*FPTR)(void));

void SWT_voidStart(void);

u8 SWT_u8Stop();

void SWT_voidCount(SWT_Count_t* CounterTimer,u16 Period);

u8 SWT_u8CheckCounterOverflow(SWT_Count_t* ConterTimer);

/*
void SWT_voidCheckActive();

u16 SWT_voidGetRemainingTime();

u16 SWT_voidGetElapsedTime();
*/


#endif /* 02_SERVICES_SWT_SWT_INTERFACE_H_ */
