/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   9 APRIL 2023                                              */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/*Include Libraries */
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include    <msp430.h>

/*Include MCAL APIs*/
#include    "../../04-MCAL/TIMER_A/TIMERA_interface.h"


/*Include HAL APIs*/


/*Include own Driver APIs*/
#include    "SWT_interface.h"
#include    "SWT_config.h"
#include    "SWT_private.h"




void SWT_voidInit(void)
{
    /*Initialize Timer A*/
    TimerInit SwtTimerInit = {TIMER_A_CLOCKSOURCE_ACLK ,
                              TIMER_A_UP_MODE ,
                              TIMERA_DIVIDER_1,
                              TIMER_A_CAPTURECOMPARE_INTERRUPT_ENABLE,
                              TIMERA_DIVIDER_EXPANSION_1
    };
    TIMER_voidInitChannel(SWT_TIMER_TO_BE_USED,&SwtTimerInit);
    /*Assign software timer handler to the callback FPTR*/
    TIMERA_voidSetCallBack(SWT_TIMER_TO_BE_USED, SWT_voidHandler);
}


static void SWT_voidHandler(void)
{
    SWT_Ticks++;
    u8 Local_u8TimerIndex ;
    for(Local_u8TimerIndex =0 ; Local_u8TimerIndex < SWT_QUEUE_LENGTH ; Local_u8TimerIndex++  )
    {
        if(TimerQueue[Local_u8TimerIndex]->Status.InstStatus == SWT_OCCUPIED)
        {

            if(TimerQueue[Local_u8TimerIndex]->Period == 0 )
            {
                /*Checks if it is only one time timer*/
                if(TimerQueue[Local_u8TimerIndex]->Status.Mode == SWT_ONCE)
                    TimerQueue[Local_u8TimerIndex]->Status.InstStatus = SWT_OVERFLOW ;
                else
                    /*if it is auto reload timer assign the value again to the timer*/
                    TimerQueue[Local_u8TimerIndex]->Period = TimerQueue[Local_u8TimerIndex]->IntialPeriod;
                /*TODO : run the FPTR or run it in background task*/
                if(TimerQueue[Local_u8TimerIndex]->FuntionToBeExecuted != NULLPTR)
                    TimerQueue[Local_u8TimerIndex]->FuntionToBeExecuted();
            }
            TimerQueue[Local_u8TimerIndex]->Period--;
        }
    }

}


u8 SWT_u8Create(SWT_Type* Timer,u16 Period ,u8 Mode,void(*FPTR)(void))
{
    u8 Local_u8TimerIndex ;
    u8 Local_u8Status = SWT_QUEUE_FULL ;
    for(Local_u8TimerIndex =0 ; Local_u8TimerIndex < SWT_QUEUE_LENGTH ; Local_u8TimerIndex++  )
    {
        if(TimerQueue[Local_u8TimerIndex] == NULLPTR ||
           TimerQueue[Local_u8TimerIndex]->Status.InstStatus == SWT_OVERFLOW )
        {
           TimerQueue[Local_u8TimerIndex] = Timer ;
           TimerQueue[Local_u8TimerIndex]->Status.InstStatus = SWT_OCCUPIED;
           TimerQueue[Local_u8TimerIndex]->Status.Mode = Mode ;
           TimerQueue[Local_u8TimerIndex]->FuntionToBeExecuted = FPTR;
           TimerQueue[Local_u8TimerIndex]->IntialPeriod = Period ;
           TimerQueue[Local_u8TimerIndex]->Period = Period ;
           Local_u8Status = SWT_TIMER_INSERTED ;
            break;
        }
    }
    return Local_u8Status;
}

void SWT_voidStop(SWT_Type* Timer)
{
    u8 Local_u8TimerIndex ;
    for(Local_u8TimerIndex =0 ; Local_u8TimerIndex < SWT_QUEUE_LENGTH ; Local_u8TimerIndex++  )
    {
        if( TimerQueue[Local_u8TimerIndex] == Timer)
        {
            //TimerQueue[Local_u8TimerIndex]=NULLPTR;
            Timer->Period = Timer->IntialPeriod;
            Timer->Status.InstStatus = SWT_EMPTY ;
            break;
        }

    }
}

void SWT_voidStart(void)
{
    TIMERA_voidStartIntervalPeriodic(SWT_TIMER_TO_BE_USED, SWT_TIMERA_TICKS);
}

void SWT_voidCount(SWT_Count_t* CounterTimer,u16 Period)
{
    CounterTimer->RequiredCounts = Period + SWT_Ticks ;
}
u8 SWT_u8CheckCounterOverflow(SWT_Count_t* ConterTimer)
{
    return SWT_Ticks >= ConterTimer->RequiredCounts;
}
