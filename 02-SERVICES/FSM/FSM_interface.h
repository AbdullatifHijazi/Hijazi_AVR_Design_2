/***************************************************************************
     Author   :   Abdelrahman-Moussa
     Date     :   09 MAR 2023
     Version  :   V1.0
***************************************************************************/

#ifndef _SERVICES_FSM_FSM_INTERFACE_H_
#define _SERVICES_FSM_FSM_INTERFACE_H_

typedef struct EV_t
{
    u8 Id  ;
    u8 Arg ;
}Event_t;

typedef struct    machine_t  Machine_t ;

typedef  void (*State_t)( Machine_t*)  ;

typedef struct
{
    State_t          State       ;
    struct EV_t      Event       ;
    QueueHandle_t    EventQueue  ;

}machine_t;

typedef struct
{
    machine_t* DestMachine  ;
    Event_t event   ;
    u16 instPeriod  ;

}eTimer_t;


#define     SYSTEM                  0

#define     USER                    20

#define     EVENT(X,Y)              X+Y           /*system events to be 20 */

#define     EV_ENTER                EVENT(SYSTEM,1)

#define     EVENT_ID                Machine->Event.Id

#define     EVENT_ARG               Machine->Event.Arg

#define     FSM_STATE(NAME)         void NAME(machine_t* Machine)

#define     FSM_NO_TRANSITION()     return;

#define     FSM_TRANSITION(NAME)    Machine->State=(State_t)NAME;\
                                    return

#define     FSM_INVOKE(NAME)        NAME(Machine)

#define     FSM_ISR_EVENT           0
#define     FSM_NORMAL_EVENT        1

#define     eHMILLI(x)              x
#define     eSECS(x)                x##0
#define     _eMINS(x)               x##00
#define     eMINS(x)                _eMINS(x)*6

void FSM_voidInit(void);

void FSM_voidCreateMachine(machine_t* Machine,
                           u8 Copy_u8Priority,u16 Copy_u8StackDepth,
                           void(*InitialState)(machine_t*),u8* TaskName);

void FSM_voidSendEvent(machine_t* Machine , Event_t Copy_Event,u8 Copy_u8EventFromISR);

void FSM_voidSetTimer(eTimer_t* Timer,u16 Copy_u16Period);

void FSM_voidResetTimer(eTimer_t* Timer);


#endif /* 02_SERVICES_FSM_FSM_INTERFACE_H_ */
