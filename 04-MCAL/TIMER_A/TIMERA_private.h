/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   8 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_TIMER_A_TIMERA_PRIVATE_H_
#define _MCAL_TIMER_A_TIMERA_PRIVATE_H_






static void (*TIMERA_INTERRUPT[TIMERA_NO_CHANNELS]) (void) = {NULLPTR};

typedef struct
{
    u16 TAxCTL          ;
    u16 TAxCCTL0        ;
    u16 TAxCCTL1        ;
    u16 TAxCCTL2        ;
    u16 DataFill1[4]    ;
    u16 TAxR            ;
    u16 TAxCCR0         ;
    u16 TAxCCR1         ;
    u16 TAxCCR2         ;
    u16 DataFill2[4]    ;
    u16 TAxEX0          ;
    u16 TAxIV           ;

}TimerA_Register;

#define TA0_BASE_ADDRESS    0x0340
#define TA1_BASE_ADDRESS    0x0380
#define TA2_BASE_ADDRESS    0x0400
#define TA3_BASE_ADDRESS    0x0440

#define TA0_REGISTERS       ((TimerA_Register*)TA0_BASE_ADDRESS)
#define TA1_REGISTERS       ((TimerA_Register*)TA1_BASE_ADDRESS)
#define TA2_REGISTERS       ((TimerA_Register*)TA2_BASE_ADDRESS)
#define TA3_REGISTERS       ((TimerA_Register*)TA3_BASE_ADDRESS)

#define TA_LIST(x)          x==0?TA0_REGISTERS:x==1?TA1_REGISTERS:x==2?TA2_REGISTERS:TA3_REGISTERS
#endif /* 04_MCAL_TIMER_A_TIMERA_PRIVATE_H_ */
