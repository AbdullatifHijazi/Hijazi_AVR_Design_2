/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   8 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_TIMER_A_TIMERA_INTERFACE_H_
#define _MCAL_TIMER_A_TIMERA_INTERFACE_H_

#define         TIMERA_NO_CHANNELS          4
#define         TIMERA0                     0
#define         TIMERA1                     1
#define         TIMERA2                     2
#define         TIMERA3                     3

#define TIMER_A_CLOCKSOURCE_EXTERNAL_TXCLK                                 TASSEL__TACLK
#define TIMER_A_CLOCKSOURCE_ACLK                                           TASSEL__ACLK
#define TIMER_A_CLOCKSOURCE_SMCLK                                          TASSEL__SMCLK
#define TIMER_A_CLOCKSOURCE_INVERTED_EXTERNAL_TXCLK                        TASSEL__INCLK

#define TIMER_A_STOP_MODE                                                  MC_0
#define TIMER_A_UP_MODE                                                    MC_1
#define TIMER_A_CONTINUOUS_MODE                                            MC_2
#define TIMER_A_UPDOWN_MODE                                                MC_3

#define TIMER_A_CAPTURECOMPARE_INTERRUPT_DISABLE                           0x00
#define TIMER_A_CAPTURECOMPARE_INTERRUPT_ENABLE                            CCIE


#define TIMERA_DIVIDER_1                                                   ID_0
#define TIMERA_DIVIDER_2                                                   ID_1
#define TIMERA_DIVIDER_4                                                   ID_2
#define TIMERA_DIVIDER_8                                                   ID_3

#define TIMERA_DIVIDER_EXPANSION_1                                         TAIDEX_0
#define TIMERA_DIVIDER_EXPANSION_2                                         TAIDEX_1
#define TIMERA_DIVIDER_EXPANSION_3                                         TAIDEX_2
#define TIMERA_DIVIDER_EXPANSION_4                                         TAIDEX_3
#define TIMERA_DIVIDER_EXPANSION_5                                         TAIDEX_4
#define TIMERA_DIVIDER_EXPANSION_6                                         TAIDEX_5
#define TIMERA_DIVIDER_EXPANSION_7                                         TAIDEX_6
#define TIMERA_DIVIDER_EXPANSION_8                                         TAIDEX_7



typedef struct
{
    u16 ClockSource ;
    u8  TimerMode   ;
    u8  ClockDivder ;
    u8  Interrupt   ;
    u8  ClockDivderExpansion;

}TimerInit;

void TIMERA_voidInit();

void TIMERA_voidSetBusyWait(u8 Copy_u8Timer,u16 Copy_u16Ticks);

void TIMERA_voidStopTimer(u8 Copy_u8Timer);

void TIMERA_voidStartIntervalSingle(u8 Copy_u8Timer,u16 Copy_u16Ticks);

void TIMERA_voidStartIntervalPeriodic(u8 Copy_u8Timer,u16 Copy_u16Ticks);

void TIMERA_voidSetCallBack(u8 Copy_u8Channel , void(*Copy_FPtr)(void));

void TIMER_voidInitChannel(u8 Copy_u8Timer,TimerInit* TA_Init);

#endif /* 04_MCAL_TIMER_A_TIMERA_INTERFACE_H_ */
