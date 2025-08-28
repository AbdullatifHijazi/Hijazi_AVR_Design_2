/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   8 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/*  Including the libraries */
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include    <msp430.h>


/*  Including own driver header files   */
#include    "TIMERA_config.h"
#include    "TIMERA_interface.h"
#include    "TIMERA_private.h"


void TIMERA_voidInit(void)
{
    /*set timers clocks and modes */

    /*  Timer0 Configuration  */
    TA0CTL  = TACLR ;                   /*  Clear TA0R , clock divider logic and count direction */
    TA0R    = 0 ;                       /*  Reseting the counting register  */
    TA0CCR0 = 0 ;                       /*  Reseting the compare register 0   */
    TA0CCR1 = 0 ;                       /*  Reseting the compare register 0   */
    TA0CCR2 = 0 ;                       /*  Reseting the compare register 0   */
    TA0CTL  = TIMERA0_CLOCK_SOURCE  |   /*  Setting input divider - Mode - enable the interrupt*/
              TIMERA0_CLOCK_DIVIDER |
              TIMERA0_MODE          ;
    TA0CCTL0 = TIMERA0_INTERRUPT_ENABLE  ;
    TA0EX0   = TIMERA0_CLOCK_DIVIDER_EXPANSION;
    TA0CTL  |= TACLR ;                   /* set TACLR bit to ensure proper reset of the timer divider logic */

    /*  Timer1 Configuration  */
    TA1CTL   = TACLR;                    /*  Clear TA1R , clock divider logic and count direction */
    TA1R     = 0 ;                       /*  Reseting the counting register  */
    TA1CCR0  = 0 ;                       /*  Reseting the compare register 0   */
    TA1CCR1  = 0 ;                       /*  Reseting the compare register 0   */
    TA1CTL   = TIMERA1_CLOCK_SOURCE  |   /*  Setting input divider - Mode - enable the interrupt*/
               TIMERA1_CLOCK_DIVIDER |
               TIMERA1_MODE          ;
    TA1CCTL0 =   TIMERA1_INTERRUPT_ENABLE   ;
    TA1EX0   = TIMERA1_CLOCK_DIVIDER_EXPANSION;
    TA1CTL  |= TACLR;                    /* set TACLR bit to ensure proper reset of the timer divider logic */

    /*  Timer2 Configuration  */
    TA2CTL  = TACLR;                    /*  Clear TA2R , clock divider logic and count direction */
    TA2R    = 0 ;                       /*  Reseting the counting register  */
    TA2CCR0 = 0 ;                       /*  Reseting the compare register 0   */
    TA2CCR1 = 0 ;                       /*  Reseting the compare register 0   */
    TA2CTL  = TIMERA2_CLOCK_SOURCE  |   /*  Setting input divider - Mode - enable the interrupt*/
              TIMERA2_CLOCK_DIVIDER |
              TIMERA2_MODE          ;
    TA2CCTL0= TIMERA2_INTERRUPT_ENABLE  ;
    TA2EX0  = TIMERA2_CLOCK_DIVIDER_EXPANSION ;
    TA2CTL  = TACLR;                    /* set TACLR bit to ensure proper reset of the timer divider logic */

    /*  Timer3 Configuration  */
    TA3CTL  = TACLR;                     /*  Clear TA3R , clock divider logic and count direction */
    TA3R    = 0 ;                        /*  Reseting the counting register  */
    TA3CCR0 = 0 ;                        /*  Reseting the compare register 0   */
    TA3CCR1 = 0 ;                        /*  Reseting the compare register 0   */
    TA3CTL  =   TIMERA3_CLOCK_SOURCE  |  /*  Setting input divider - Mode - enable the interrupt*/
                TIMERA3_CLOCK_DIVIDER |
                TIMERA3_MODE          ;
    TA3CCTL0=   TIMERA3_INTERRUPT_ENABLE  ; /*      */
    TA3EX0  =  TIMERA3_CLOCK_DIVIDER_EXPANSION ;
    TA3CTL  = TACLR ;                    /* set TACLR bit to ensure proper reset of the timer divider logic */
}

void TIMER_voidInitChannel(u8 Copy_u8Timer,TimerInit* TA_Init)
{
    TimerA_Register* TA_Reg = TA_LIST(Copy_u8Timer);
    /*Resetting Registers*/
    TA_Reg->TAxCTL = TACLR ;
    TA_Reg->TAxR = 0 ;
    TA_Reg->TAxCCR0 = 0;
    TA_Reg->TAxCCR1 = 0;
    /*TA0 has 3 compare match*/
    if(Copy_u8Timer == TIMERA0)
        TA_Reg->TAxCCR2 = 0;
    /* Assign the configuration to the registers */
    TA_Reg->TAxCTL = TA_Init -> ClockSource |
                     TA_Init -> TimerMode   |
                     TA_Init -> ClockDivder ;
    TA_Reg->TAxCCTL0 = TA_Init -> Interrupt ;
    TA_Reg->TAxEX0 = TA_Init-> ClockDivderExpansion ;

}

void TIMERA_voidSetBusyWait(u8 Copy_u8Timer,u16 Copy_u16Ticks)
{
    switch(Copy_u8Timer)
    {
        case TIMERA0:
            TA0CTL &= (~TIMER_A_UPDOWN_MODE) ;      /*   Halt the timer     */
            TA0CTL |= TIMER_A_UP_MODE ;             /*   start counting     */
            TA0CCR0 =   Copy_u16Ticks  ;            /*   Assign the number of ticks in compare register   */
            while( CCIFG & TA0CCTL0 == 0 )  ;       /*   polling until the flag of compare is set    */
            TA0CCTL0 &= ~CCIFG  ;                   /*   Clear the flag  */
            TIMERA_voidStopTimer(TIMERA0);          /*   Stop Timer */
            TA0CCR0=0   ;                           /*   Reset the compare register  */
            break;

        case TIMERA1:
            TA1CCR0=Copy_u16Ticks;                 /*   Assign the number of ticks in compare register   */
            while( CCIFG & TA1CCTL0 == 0 );        /*   polling until the flag of compare is set    */
            TA1CCTL0 &=~CCIFG;                     /*   Clear the flag  */
            TA1R    = 0 ;                          /*   Reseting the timer register */
            TA1CCR0=0;                             /*   Reset the compare register  */
            break;

        case TIMERA2:
            TA2CCR0=Copy_u16Ticks;                 /*   Assign the number of ticks in compare register   */
            while( CCIFG & TA2CCTL0 == 0 );        /*   polling until the flag of compare is set    */
            TA2CCTL0 &=~CCIFG;                     /*   Clear the flag  */
            TA2R    = 0 ;                          /*   Reseting the timer register */
            TA2CCR0=0;                             /*   Reset the compare register  */
            break;

        case TIMERA3:
            TA3CCR0=Copy_u16Ticks;                 /*   Assign the number of ticks in compare register   */
            while( CCIFG & TA3CCTL0 == 0 );        /*   polling until the flag of compare is set    */
            TA3CCTL0 &=~CCIFG;                     /*   Clear the flag  */
            TA3R    = 0 ;                          /*   Reseting the timer register */
            TA3CCR0=0;                             /*   Reset the compare register  */
            break;
    }
}

u16 TIMERA_u16GetElapsedTime(u8 Copy_u8Timer)
{
   u16 Local_u16ElapsedTime=0   ;
    switch(Copy_u8Timer)
   {
        case TIMERA0:
            Local_u16ElapsedTime=TA0CCR0-TA0R   ;
            break;

        case TIMERA1:
            Local_u16ElapsedTime=TA1CCR0-TA1R   ;
            break;

        case TIMERA2:
            Local_u16ElapsedTime=TA2CCR0-TA2R   ;
            break   ;

        case TIMERA3:
            Local_u16ElapsedTime=TA3CCR0-TA3R   ;
            break   ;
   }
    Local_u16ElapsedTime=(u64)(Local_u16ElapsedTime*1000)/32768 ;
    return Local_u16ElapsedTime;
}
void TIMERA_voidStopTimer(u8 Copy_u8Timer)
{
    TimerA_Register* TA_Reg = TA_LIST(Copy_u8Timer);
    /*Halt the timer*/
    TA_Reg -> TAxCTL   &= (~TIMER_A_UPDOWN_MODE) ;
    /*Disable the interrupt*/
    TA_Reg -> TAxCCTL0 &= ~TIMER_A_CAPTURECOMPARE_INTERRUPT_ENABLE ;
    /*Resetting the counter*/
    TA_Reg -> TAxR      = 0 ;

}
void TIMERA_voidStartIntervalSingle(u8 Copy_u8Timer,u16 Copy_u16Ticks)
{

}
void TIMERA_voidStartIntervalPeriodic(u8 Copy_u8Timer,u16 Copy_u16Ticks)
{

    TimerA_Register* TA_Reg = TA_LIST(Copy_u8Timer);
    /*Halt the timer */
    TA_Reg -> TAxCTL    &=  (~TIMER_A_UPDOWN_MODE);
    /*Assign the compare value to register  */
    TA_Reg -> TAxCCR0   =  Copy_u16Ticks ;
    /*Enable the interrupt */
    TA_Reg -> TAxCCTL0 |=  TIMER_A_CAPTURECOMPARE_INTERRUPT_ENABLE;
    /*start counting */
    TA_Reg -> TAxCTL   |=  TIMER_A_UP_MODE ;
}


/*********************************  Interrupt Section *****************************************/

void TIMERA_voidSetCallBack(u8 Copy_u8Channel , void(*Copy_FPtr)(void))
{
    TIMERA_INTERRUPT[Copy_u8Channel] = Copy_FPtr ;
}

/*Removed due to RTOS */
//ISR(TIMER0_A0_VECTOR ,TIMER0_gHandle_CH0_ISR)
//{
//    TIMERA_INTERRUPT[TIMERA0]();
//
//}
ISR(TIMER0_A1_VECTOR ,TIMER0_gHandle_CH1_ISR)
{
    switch(__even_in_range(TA0IV,18))
       {
       case TA0IV_NONE:        /* No Interrupt pending */
           break;

       case TA0IV_TACCR1:      /* Vector 02h:  Capture/compare 1; Interrupt Flag  TA1CCR1_CCIFG   */
           break;
       case TA0IV_TACCR2:
           break;
       case TA0IV_3:           /* Vector 06h:  Capture/compare 3; Interrupt Flag  Reserved   */
           break;

       case TA0IV_4:           /* Vector 08h:  Capture/compare 4; Interrupt Flag  Reserved   */
           break;

       case TA0IV_5:           /* Vector 10h:  Capture/compare 5; Interrupt Flag  Reserved   */
           break;

       case TA0IV_6:           /* Vector 12h:  Capture/compare 6; Interrupt Flag  Reserved   */
           break;

       case TA0IV_TAIFG:       /* Vector 14h:  Timer overflow; Interrupt Flag: TA1CTL TAIFG;   */
           break;

       default:
           break;
       }

}
ISR(TIMER1_A0_VECTOR ,TIMER1_gHandle_CH0_ISR)
{
    TIMERA_INTERRUPT[TIMERA1]();
}

ISR(TIMER1_A1_VECTOR ,TIMER1_gHandle_CH1_ISR)
{
    switch(__even_in_range(TA1IV,18))
    {
        case TA1IV_NONE:        /* No Interrupt pending */
            break;

        case TA1IV_TACCR1:      /* Vector 02h:  Capture/compare 1; Interrupt Flag  TA1CCR1_CCIFG   */
            break;

        case TA1IV_3:           /* Vector 06h:  Capture/compare 3; Interrupt Flag  Reserved   */
            break;

        case TA1IV_4:           /* Vector 08h:  Capture/compare 4; Interrupt Flag  Reserved   */
            break;

        case TA1IV_5:           /* Vector 10h:  Capture/compare 5; Interrupt Flag  Reserved   */
            break;

        case TA1IV_6:           /* Vector 12h:  Capture/compare 6; Interrupt Flag  Reserved   */
            break;

        case TA1IV_TAIFG:       /* Vector 14h:  Timer overflow; Interrupt Flag: TA1CTL TAIFG;   */
            break;

        default:
            break;

    }

}


ISR(TIMER2_A0_VECTOR ,TIMER2_gHandle_CH0_ISR)
{
    TIMERA_INTERRUPT[TIMERA2]();
}

ISR(TIMER2_A1_VECTOR ,TIMER2_gHandle_CH1_ISR)
{
    switch(__even_in_range(TA2IV,18))
    {
    case TA2IV_NONE:        /* No Interrupt pending */
        break;

    case TA2IV_TACCR1:      /* Vector 02h:  Capture/compare 1; Interrupt Flag  TA1CCR1_CCIFG   */
        break;

    case TA2IV_3:           /* Vector 06h:  Capture/compare 3; Interrupt Flag  Reserved   */
        break;

    case TA2IV_4:           /* Vector 08h:  Capture/compare 4; Interrupt Flag  Reserved   */
        break;

    case TA2IV_5:           /* Vector 10h:  Capture/compare 5; Interrupt Flag  Reserved   */
        break;

    case TA2IV_6:           /* Vector 12h:  Capture/compare 6; Interrupt Flag  Reserved   */
        break;

    case TA2IV_TAIFG:       /* Vector 14h:  Timer overflow; Interrupt Flag: TA1CTL TAIFG;   */
        break;

    default:
        break;

    }

}
ISR(TIMER3_A0_VECTOR ,TIMER3_gHandle_CH0_ISR)
{
    TIMERA_INTERRUPT[TIMERA3]();
}

ISR(TIMER3_A1_VECTOR ,TIMER3_gHandle_CH1_ISR)
{
    switch( __even_in_range(TA3IV,18)   )
    {
        case TA3IV_NONE:        /* No Interrupt pending */
            break;

        case TA3IV_TACCR1:      /* Vector 02h:  Capture/compare 1; Interrupt Flag  TA1CCR1_CCIFG   */
            break;

        case TA2IV_3:           /* Vector 06h:  Capture/compare 3; Interrupt Flag  Reserved   */
            break;

        case TA2IV_4:           /* Vector 08h:  Capture/compare 4; Interrupt Flag  Reserved   */
            break;

        case TA2IV_5:           /* Vector 10h:  Capture/compare 5; Interrupt Flag  Reserved   */
            break;

        case TA2IV_6:           /* Vector 12h:  Capture/compare 6; Interrupt Flag  Reserved   */
            break;

        case TA2IV_TAIFG:       /* Vector 14h:  Timer overflow; Interrupt Flag: TA1CTL TAIFG;   */
            break;

        default:
            break;

    }
}

