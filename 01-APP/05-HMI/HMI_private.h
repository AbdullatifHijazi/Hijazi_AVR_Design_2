/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   11 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _APP_05_HMI_HMI_PRIVATE_H_
#define _APP_05_HMI_HMI_PRIVATE_H_


TimerHandle_t UpButtonTimer;
TimerHandle_t DownButtonTimer;

eTimer_t HMI_Timer={.DestMachine=&HMI,
                    .event={EV_UPDATE_READINGS,0}
                    };

eTimer_t HMI_Timeout={.DestMachine=&HMI,
                      .event={EV_TIMEOUT,0}
                      };
eTimer_t HMI_DefaultBack={.DestMachine=&HMI,
                          .event={EV_DEFAULT_BACK,0}};
typedef struct
{
    MainScreen_t Main ;
    SubScreen_t  Sub  ;
}Screen_t;
Screen_t CurrentScreen;

typedef union
{

    struct
    {
        u8 Upper [14];
        u8 UpperSeg[2];
        u8 LF;
        u8 Lower [14];
        u8 LowerSeg[2];
    }Row;
    u8 LcdBuffer[33];

}Lcd_t;

Lcd_t Lcd;

typedef struct
{
    u8 UpSwitchLong     : 1 ;
    u8 DownSwitchLong   : 1 ;
    u8 SubScreen        : 1 ;

}HMI_Status_t;

HMI_Status_t HMI_Status ;
#define     CLEAR_BUFFER()          memset(Lcd.Row.Lower,' ',sizeof(Lcd.Row.Lower));\
                                    memset(Lcd.Row.Upper,' ',sizeof(Lcd.Row.Upper))
static void HMI_voidDownSwitcheHandler(void);

static void HMI_voidUpSwitcheHandler(void);

static void HMI_voidCreateScreen(void);
void HMI_voidCreateConfigScreen(u8 ScreenType);
static void HMI_voidLongPressHandle(TimerHandle_t xTimer);

FSM_STATE(DISPLAY_READINGS);

FSM_STATE(POWER_SAVE);

FSM_STATE(CONFIG);

FSM_STATE(SD_CARD);

FSM_STATE(BURDENS);

FSM_STATE(CALIBRATE);

FSM_STATE(PULSE_GEN);
#endif /* 01_APP_05_HMI_HMI_PRIVATE_H_ */
