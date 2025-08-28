/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   8 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_TIMER_A_TIMERA_CONFIG_H_
#define _MCAL_TIMER_A_TIMERA_CONFIG_H_




/*Timer0_A Configuration */

#define     TIMERA0_CLOCK_SOURCE                    TIMER_A_CLOCKSOURCE_ACLK
#define     TIMERA0_CLOCK_DIVIDER                   TIMERA_DIVIDER_1
#define     TIMERA0_CLOCK_DIVIDER_EXPANSION         TIMERA_DIVIDER_EXPANSION_1
#define     TIMERA0_MODE                            TIMER_A_STOP_MODE
#define     TIMERA0_INTERRUPT_ENABLE                TIMER_A_CAPTURECOMPARE_INTERRUPT_ENABLE

/*Timer1_A Configuration */

#define     TIMERA1_CLOCK_SOURCE                    TIMER_A_CLOCKSOURCE_SMCLK
#define     TIMERA1_CLOCK_DIVIDER                   TIMERA_DIVIDER_1
#define     TIMERA1_CLOCK_DIVIDER_EXPANSION         TIMERA_DIVIDER_EXPANSION_5
#define     TIMERA1_MODE                            TIMER_A_STOP_MODE
#define     TIMERA1_INTERRUPT_ENABLE                TIMER_A_CAPTURECOMPARE_INTERRUPT_ENABLE


/*Timer2_A Configuration */

#define     TIMERA2_CLOCK_SOURCE                    TIMER_A_CLOCKSOURCE_ACLK
#define     TIMERA2_CLOCK_DIVIDER                   TIMERA_DIVIDER_1
#define     TIMERA2_CLOCK_DIVIDER_EXPANSION         TIMERA_DIVIDER_EXPANSION_1
#define     TIMERA2_MODE                            TIMER_A_STOP_MODE
#define     TIMERA2_INTERRUPT_ENABLE                TIMER_A_CAPTURECOMPARE_INTERRUPT_DISABLE


/*Timer3_A Configuration */

#define     TIMERA3_CLOCK_SOURCE                    TIMER_A_CLOCKSOURCE_ACLK
#define     TIMERA3_CLOCK_DIVIDER                   TIMERA_DIVIDER_1
#define     TIMERA3_CLOCK_DIVIDER_EXPANSION         TIMERA_DIVIDER_EXPANSION_1
#define     TIMERA3_MODE                            TIMER_A_STOP_MODE
#define     TIMERA3_INTERRUPT_ENABLE                TIMER_A_CAPTURECOMPARE_INTERRUPT_DISABLE


#endif /* 04_MCAL_TIMER_A_TIMERA_CONFIG_H_ */
