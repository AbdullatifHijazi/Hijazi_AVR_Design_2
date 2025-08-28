/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   09 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/*Including libraries*/
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

/*Including MCAL Drivers*/
#include    "../../04-MCAL/TIMER_A/TIMERA_interface.h"


/*Including HAL Drivers*/

/*Include Service layer*/
#include    "../../02-SERVICES/FreeRTOS/FreeRTOS.h"
#include    "../../02-SERVICES/FreeRTOS/task.h"
#include    "../../02-SERVICES/FreeRTOS/queue.h"

/*Including own drivers header files*/
#include    "FSM_interface.h"
#include    "FSM_config.h"
#include    "FSM_private.h"


void FSM_voidInit(void)
{
    TimerInit FSM_Timer= {.ClockDivder = TIMERA_DIVIDER_1,
                          .ClockDivderExpansion=TIMERA_DIVIDER_EXPANSION_1,
                          .ClockSource=TIMER_A_CLOCKSOURCE_ACLK,
                          .TimerMode=TIMER_A_UP_MODE,
                          .Interrupt=TIMER_A_CAPTURECOMPARE_INTERRUPT_ENABLE,
                          };
    TIMER_voidInitChannel(TIMERA1,&FSM_Timer);
    TIMERA_voidSetCallBack(TIMERA1, FSM_voidHandleEventTimers);
    TIMERA_voidStartIntervalPeriodic(TIMERA1, 3276);

}

void FSM_voidCreateMachine(machine_t* Machine,u8 Copy_u8Priority,
                           u16 Copy_u8StackDepth,
                           void(*InitialState)(machine_t*),
                           u8*TaskName)
{
    /*Assign the initial state to be run at first*/
    Machine->State = (State_t)InitialState ;
    /*Create a queue of the events to be passed to the state machine*/
    Machine->EventQueue = xQueueCreate(FSM_QUEUE_LENGTH,sizeof(Machine->Event));
    /*Creating a task of the state machine*/
    xTaskCreate((TaskFunction_t)FSM_voidTaskDispatcher, /*Task Function to be run*/
                (char*)TaskName,   /*the Name of the Task*/
                Copy_u8StackDepth,/*Stack depth*/
                Machine,    /*Parameter to be passed to the function when it runs*/
                Copy_u8Priority,/*priority of the of the task*/
                NULL);/*Pointer of the function if you want to change it in run time */

}
static void FSM_voidTaskDispatcher(machine_t* Machine)
{
    EVENT_ID = EV_ENTER ;
    State_t PrevState;
    do
    {
        /*Save old state to see if a transition has occurred*/
        PrevState = Machine->State;
        /*invoke the machine with the current event*/
        Machine->State((Machine_t*)Machine) ;
        /*check if there is a transition occurred*/
        if(PrevState != Machine->State )
        {
            /*if a transition occurred invoke the machine with EV_ENTER */
            EVENT_ID = EV_ENTER ;
            Machine->State((Machine_t*)Machine) ;
        }

    }while(xQueueReceive(Machine->EventQueue,&Machine->Event, portMAX_DELAY)==pdTRUE);


}
void FSM_voidSendEvent(machine_t* Machine , Event_t Copy_Event,u8 Copy_u8EventFromISR)
{
    if(Copy_u8EventFromISR == FSM_ISR_EVENT)
    {
        /*to avoid the problem from sending event from ISR*/
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        xQueueSendFromISR(Machine->EventQueue, &Copy_Event, &xHigherPriorityTaskWoken);
    }
    else
        /*for any other  */
        xQueueSend(Machine->EventQueue,&Copy_Event,portMAX_DELAY);
}

void FSM_voidSetTimer(eTimer_t* Timer,u16 Copy_u16Period)
{
    u8 Local_u8TimerIndex;
    for(Local_u8TimerIndex=0;Local_u8TimerIndex <FSM_TIMER_QUEUE_LENGTH ;Local_u8TimerIndex++ )
    {
        if( EventTimerQueue[Local_u8TimerIndex] == NULLPTR )
        {
            EventTimerQueue[Local_u8TimerIndex] = Timer;
            Timer->instPeriod = Copy_u16Period ;
            break;
        }
    }

}

void FSM_voidResetTimer(eTimer_t* Timer)
{
    u8 Local_u8TimerIndex;
    for(Local_u8TimerIndex=0;Local_u8TimerIndex <FSM_TIMER_QUEUE_LENGTH ;Local_u8TimerIndex++ )
    {
        if(EventTimerQueue[Local_u8TimerIndex] == Timer)
        {
            Timer->instPeriod = 0 ;
            EventTimerQueue[Local_u8TimerIndex] =NULLPTR;
        }
    }
}
static void FSM_voidHandleEventTimers(void)
{
    u8 Local_u8TimerIndex;
    for(Local_u8TimerIndex=0;Local_u8TimerIndex <FSM_TIMER_QUEUE_LENGTH ;Local_u8TimerIndex++ )
    {
        /*check that the location is contains a pointer of timer*/
        if( EventTimerQueue[Local_u8TimerIndex] != NULLPTR )
        {
            EventTimerQueue[Local_u8TimerIndex]->instPeriod--;
            if(EventTimerQueue[Local_u8TimerIndex]->instPeriod == 0)
            {
                /*if the time of the event has come send the event to the queue */
                BaseType_t xHigherPriorityTaskWoken = pdFALSE;
                xQueueSendFromISR(EventTimerQueue[Local_u8TimerIndex]->DestMachine->EventQueue,
                                  &EventTimerQueue[Local_u8TimerIndex]->event,
                                  &xHigherPriorityTaskWoken);
                /*Reset the location of the timer to be available to any other timer*/
                EventTimerQueue[Local_u8TimerIndex] = NULLPTR ;
            }
        }
    }
}
