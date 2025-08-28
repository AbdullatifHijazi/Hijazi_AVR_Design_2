/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   09 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _SERVICES_FSM_FSM_PRIVATE_H_
#define _SERVICES_FSM_FSM_PRIVATE_H_

static void FSM_voidTaskDispatcher(machine_t* Machine);

typedef struct
{
    QueueHandle_t DestMachineQ  ;
    Event_t event   ;
    u16 instPeriod  ;
}intsTimer;

eTimer_t* EventTimerQueue[FSM_TIMER_QUEUE_LENGTH];

static void FSM_voidHandleEventTimers(void);

#endif /* 02_SERVICES_FSM_FSM_PRIVATE_H_ */
