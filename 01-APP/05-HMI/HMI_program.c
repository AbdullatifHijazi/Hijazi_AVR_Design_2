/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   11 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/*Include Libraries*/
#include <01-APP/11-PeriodicStoring/PS_interface.h>
#include    <STD_TYPES.h>
#include    <UTILES.h>
#include    <BIT_MATH.h>
#include    <stdio.h>
#include    <string.h>


/*Include MCAL Layer*/
#include    <GPIO_interface.h>
#include    <RTC_interface.h>


/*Include HAL Layer*/
#include    <LCD_interface.h>
#include    <BUZZER_interface.h>
#include    <LED_interface.h>


/*Include Service layer*/
#include    <FreeRTOS.h>
#include    <task.h>
#include    <queue.h>
#include    <timers.h>
#include    <SWTIMER_interface.h>
#include    <FSM_interface.h>


/*Include Application Layer*/
#include    <SystemConfiguration.h>
#include    <METERING_interface.h>
#include    <USB_interface.h>
#include    <HMI_interface.h>
#include    <HMI_config.h>
#include    <HMI_private.h>

#pragma diag_suppress 190
/***************************************************************************
 *
 * Function Name :  HMI_voidInit
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function is meant to initialize the HMI Module.
 *
 ***************************************************************************/
void HMI_voidInit(void)
{
    /*Initialize Switches*/
    GPIO_voidEnablePinInterrupt(GPIO_PORT02, GPIO_PIN_2);
    GPIO_voidEnablePinInterrupt(GPIO_PORT02, GPIO_PIN_3);
    GPIO_voidSetCallBack(GPIO_PORT02, GPIO_PIN_2, HMI_voidDownSwitcheHandler);
    GPIO_voidSetCallBack(GPIO_PORT02, GPIO_PIN_3, HMI_voidUpSwitcheHandler);

    /*Create HMI State machine*/
    FSM_voidCreateMachine(&HMI,
                          1,
                          350,
                          DISPLAY_READINGS,
                          "HMI");

    UpButtonTimer   = xTimerCreate(NULL,300/*pdMS_TO_TICKS((u64)3000)*/, pdFALSE, NULL, HMI_voidLongPressHandle);
    DownButtonTimer = xTimerCreate(NULL,300/*pdMS_TO_TICKS((u64)3000)*/, pdFALSE, NULL, HMI_voidLongPressHandle);

    memset(Lcd.LcdBuffer,' ',sizeof(Lcd.LcdBuffer));
    Lcd.Row.LF='\n';
}


/***************************************************************************
 *
 * Function Name :  HMI_voidSwitchesHandler
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function is meant to handle the interrupt of the switches.
 *
 ***************************************************************************/
static void HMI_voidLongPressHandle(TimerHandle_t xTimer)
{
    Event_t Switch={.Id  = EV_BUTTON};
    if(xTimer == UpButtonTimer)
    {
        Switch.Arg=UP_BUTTON_LONG;
        HMI_Status.UpSwitchLong = 1 ;
    }
    else
    {
        Switch.Arg=DOWN_BUTTON_LONG;
        HMI_Status.DownSwitchLong = 1 ;
    }
    FSM_voidSendEvent(&HMI, Switch, FSM_ISR_EVENT);
}

static void HMI_voidUpSwitcheHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    switch(GPIO_voidGetPinInterruptEdge(GPIO_PORT02, GPIO_PIN_3))
    {
        case GPIO_HIGH_TO_LOW:
        {
            xTimerStartFromISR(UpButtonTimer,&xHigherPriorityTaskWoken);
            GPIO_voidSetPinInterruptEdge(GPIO_PORT02, GPIO_PIN_3,GPIO_LOW_TO_HIGH);
        }
        break;

        case GPIO_LOW_TO_HIGH:
        {

            if(HMI_Status.UpSwitchLong == 0 )
            {
                xTimerStopFromISR(UpButtonTimer,&xHigherPriorityTaskWoken);
                Event_t UpSwitch={.Id  = EV_BUTTON,
                .Arg=UP_BUTTON};
                FSM_voidSendEvent(&HMI, UpSwitch,FSM_ISR_EVENT );
            }
            HMI_Status.UpSwitchLong = 0 ;
            GPIO_voidSetPinInterruptEdge(GPIO_PORT02, GPIO_PIN_3,GPIO_HIGH_TO_LOW);
        }
        break;
    }

}
static void HMI_voidDownSwitcheHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    switch(GPIO_voidGetPinInterruptEdge(GPIO_PORT02, GPIO_PIN_2))
    {
        case GPIO_HIGH_TO_LOW:
        {
            xTimerStartFromISR(DownButtonTimer,&xHigherPriorityTaskWoken);
            GPIO_voidSetPinInterruptEdge(GPIO_PORT02, GPIO_PIN_2,GPIO_LOW_TO_HIGH);
        }
        break;

        case GPIO_LOW_TO_HIGH:
        {

            if(HMI_Status.DownSwitchLong == 0 )
            {
                xTimerStopFromISR(DownButtonTimer,&xHigherPriorityTaskWoken);
                Event_t DownSwitch={.Id  = EV_BUTTON,
                .Arg=DOWN_BUTTON};
                FSM_voidSendEvent(&HMI, DownSwitch,FSM_ISR_EVENT );
            }
            HMI_Status.DownSwitchLong = 0 ;
            GPIO_voidSetPinInterruptEdge(GPIO_PORT02, GPIO_PIN_2,GPIO_HIGH_TO_LOW);
        }
        break;
    }
}
/***************************************************************************
 *
 * Function Name :  DISPLAY_READINGS
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function is meant to handle the interrupt of the switches.
 *
 ***************************************************************************/
FSM_STATE(DISPLAY_READINGS)
{
    switch(EVENT_ID)
    {
        case EV_ENTER:
            CurrentScreen.Main = FIRST_SCREEN;
            FSM_voidSetTimer(&HMI_Timeout, eMINS(1));
            if(PS_u8GetSdCardStatus())
                memcpy(Lcd.Row.UpperSeg,"SD",2);
            break;

        case EV_RTC_MIN:
            break;

        case EV_BUTTON:
            FSM_voidResetTimer(&HMI_Timeout);
            switch(EVENT_ARG)
            {
                case  UP_BUTTON:
                    CurrentScreen.Main++;
                    if(CurrentScreen.Main == SCREEN_MAX_NO )
                        CurrentScreen.Main = FIRST_SCREEN ;
                    break;

                case DOWN_BUTTON:
                    if(CurrentScreen.Main == FIRST_SCREEN )
                        CurrentScreen.Main = SCREEN_MAX_NO-((MainScreen_t)1);
                    else
                        CurrentScreen.Main--;

                    break;

                case UP_BUTTON_LONG:
                    FSM_TRANSITION(CONFIG);

                case DOWN_BUTTON_LONG:

                    break;

            }
            FSM_voidSetTimer(&HMI_Timeout, 600);
        case EV_RTC_SEC:
        case EV_UPDATE_READINGS:
            HMI_voidCreateScreen();
            LCD_voidWriteStringToLCD(Lcd.LcdBuffer);
                break;

            case EV_TIMEOUT:
                LCD_voidSetStatus(OFF);
                FSM_TRANSITION(POWER_SAVE);


    }
}
/***************************************************************************
 *
 * Function Name :  POWER_SAVE
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function is meant to handle HMI in power save.
 *
 ***************************************************************************/
FSM_STATE(POWER_SAVE)
{
    switch(EVENT_ID)
    {
        case EV_ENTER:
            break;

        case EV_BUTTON:
            LCD_voidSetStatus(ON);
            EVENT_ID = EV_UPDATE_READINGS;
            FSM_INVOKE(DISPLAY_READINGS);
            FSM_TRANSITION(DISPLAY_READINGS);

        case EV_RTC_SEC:
            break;

        case EV_RTC_MIN:
            break;




    }
}

/***************************************************************************
 *
 * Function Name :  CONFIG
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function is meant to setting configuration through
 *                  LCD.
 *
 ***************************************************************************/
FSM_STATE(CONFIG)
{
    switch(EVENT_ID)
    {
        case EV_ENTER:
            CLEAR_BUFFER();
            memcpy(Lcd.Row.Upper,"Configuration",sizeof("Configuration")-1);
            CurrentScreen.Main = FIRST_SCREEN;
            LCD_voidWriteStringToLCD(Lcd.LcdBuffer);
            FSM_voidSetTimer(&HMI_DefaultBack, eSECS(30));
            break;

        case EV_BUTTON:
            FSM_voidResetTimer(&HMI_DefaultBack);
            switch(EVENT_ARG)
            {
            case UP_BUTTON:
                if(!HMI_Status.SubScreen)
                {
                CurrentScreen.Main++;
                if(CurrentScreen.Main == SCREEN_CONFIG_MAX )
                    CurrentScreen.Main = FIRST_SCREEN ;
                }
                else
                {
                    CurrentScreen.Sub++;
                    if(CurrentScreen.Sub==7)
                        CurrentScreen.Sub=0;
                }
                break;

            case  DOWN_BUTTON:
                if(!HMI_Status.SubScreen)
                {
                    if(CurrentScreen.Main == FIRST_SCREEN )
                        CurrentScreen.Main = SCREEN_CONFIG_MAX-1;

                    else
                        CurrentScreen.Main--;
                }
                else
                {
                    if(CurrentScreen.Sub == 0 )
                        CurrentScreen.Sub = 6;
                    else
                    CurrentScreen.Sub--;
                }
                break;

            case  DOWN_BUTTON_LONG:
                if(HMI_Status.SubScreen)
                {
                    HMI_Status.SubScreen=0;
                    break;
                }
                else
                    FSM_TRANSITION(DISPLAY_READINGS);

                case UP_BUTTON_LONG:
                    switch(CurrentScreen.Main)
                    {
                        case SCREEN_SD_CARD:
                        {
                            Event_t activate={EV_PS_ACTIVATE,0};
                            if(!PS_u8GetPsStatus())
                                activate.Id=EV_PS_ACTIVATE;
                            else
                                activate.Id=EV_PS_IDLE;

                            FSM_voidSendEvent(&PS, activate, FSM_NORMAL_EVENT);
                            FSM_voidSetTimer(&HMI_DefaultBack, eSECS(2));
                            CLEAR_BUFFER();
                            memcpy(Lcd.Row.Upper,"Done!",sizeof("Done!")-1);
                            LCD_voidWriteStringToLCD(Lcd.LcdBuffer);
                            FSM_NO_TRANSITION();
                        }
                        case SCREEN_CALIBRATE:
                        {
                            Event_t calibrate={EV_CALIBRATE,0};
                            FSM_voidSendEvent(&Metering,calibrate,FSM_NORMAL_EVENT);
                            memset(Lcd.Row.Lower,' ',sizeof(Lcd.Row.Lower));
                            memcpy(Lcd.Row.Lower,"Started!",sizeof("Started!")-1);
                            FSM_voidSetTimer(&HMI_DefaultBack, eSECS(2));
                            LCD_voidWriteStringToLCD(Lcd.LcdBuffer);
                            FSM_NO_TRANSITION();
                        }
                        case SCREEN_OFFSETS:
                        case SCREEN_BURDINS:
                            HMI_Status.SubScreen=1;
                            break;
                        case SCREEN_PULSE_GENRATOR:
                            break;

                    }

            }
            HMI_voidCreateConfigScreen(HMI_Status.SubScreen);
            LCD_voidWriteStringToLCD(Lcd.LcdBuffer);
            FSM_voidSetTimer(&HMI_DefaultBack, eSECS(30));
            break;

            case EV_DEFAULT_BACK:
                FSM_TRANSITION(DISPLAY_READINGS);

    }
}
/***************************************************************************
 *
 * Function Name :  HMI_voidCreateScreen
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function is meant to create the screen to be shown on LCD
 *
 ***************************************************************************/
static void HMI_voidCreateScreen(void)
{
    memset(Lcd.Row.Lower,' ',sizeof(Lcd.Row.Lower));
    memset(Lcd.Row.Upper,' ',sizeof(Lcd.Row.Upper));
    u8 TerminationIndex;
    switch (CurrentScreen.Main)
    {
        case SCREEN_CURRENT_CH1 :
        case SCREEN_CURRENT_CH2 :
        case SCREEN_CURRENT_CH3 :
        case SCREEN_CURRENT_CH4 :
        case SCREEN_CURRENT_CH5 :
        case SCREEN_CURRENT_CH6 :
        case SCREEN_CURRENT_CH7 :
        {
            s32 CurrentValue = METERING_voidGetChannelAverage(CurrentScreen.Main);
            u16 Voltage = METERING_voidGetSupplyVoltage();
            if(CurrentValue > 1000)
                TerminationIndex = sprintf((char*)Lcd.Row.Lower , "I%d=%dmA" , (CurrentScreen.Main+1) , (s16)CurrentValue/1000);
            else
                TerminationIndex = sprintf((char*)Lcd.Row.Lower , "I%d=%duA" , (CurrentScreen.Main+1) , (s16)CurrentValue);
            Lcd.Row.Lower[TerminationIndex]=' ';
            TerminationIndex = sprintf((char*)Lcd.Row.Upper , "V=%d.%dV" ,Voltage/100, Voltage%100);
            Lcd.Row.Upper[TerminationIndex]=' ';

        }
            break;

        case SCREEN_DATE_TIME:
        {
            Calendar DateTime;
            RTC_voidGetDateTime(&DateTime);
            TerminationIndex=sprintf((char*)Lcd.Row.Lower,"%d/%d/%d",DateTime.DayOfMonth,DateTime.Month,DateTime.Year);
            Lcd.Row.Lower[TerminationIndex]=' ';
            TerminationIndex=sprintf((char*)Lcd.Row.Upper,"%d:%d:%d",DateTime.HOUR,DateTime.MIN,DateTime.SEC);
            Lcd.Row.Upper[TerminationIndex]=' ';
        }
            break;

        case SCREEN_VERSION:
            memcpy(Lcd.Row.Upper,BT_VERSION,sizeof(BT_VERSION)-1);
            break;


    }


}
/***************************************************************************
 *
 * Function Name :  HMI_voidCreateScreen
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function is meant to create the screen to be shown on LCD
 *
 ***************************************************************************/
void HMI_voidCreateConfigScreen(u8 ScreenType)
{
    CLEAR_BUFFER();

    switch(CurrentScreen.Main)
    {
        case SCREEN_SD_CARD:
            if(PS_u8GetPsStatus())
                memcpy(Lcd.Row.Upper,DISABLE_SD_SCREEN_UPPER,sizeof(DISABLE_SD_SCREEN_UPPER)-1);
            else
                memcpy(Lcd.Row.Upper,ENABLE_SD_SCREEN_UPPER,sizeof(ENABLE_SD_SCREEN_UPPER)-1);

            memcpy(Lcd.Row.Lower,SD_SCREEN_LOWER,sizeof(SD_SCREEN_LOWER)-1);
            break;

        case SCREEN_PULSE_GENRATOR:
            memcpy(Lcd.Row.Upper,PULSE_GENERATOR_UPPER,sizeof(PULSE_GENERATOR_UPPER)-1);
            memcpy(Lcd.Row.Lower,PULSE_GENERATOR_LOWER,sizeof(PULSE_GENERATOR_LOWER)-1);
            break;

        case SCREEN_BURDINS:
            if(!ScreenType)
                memcpy(Lcd.Row.Upper,BURDINS_SCREEN,sizeof(BURDINS_SCREEN)-1);
            else
            {
                u16 BurdenValue=METERING_u16GetBurdenValue(CurrentScreen.Sub);
                u8 Ter;
                Ter=sprintf((char*)Lcd.Row.Upper,"R%d",CurrentScreen.Sub+1);
                Lcd.Row.Upper[Ter]=' ';
                Ter=sprintf((char*)Lcd.Row.Lower,"%d.%d Ohms",BurdenValue/100,BurdenValue%100);
                Lcd.Row.Lower[Ter]=' ';
            }
            break;

        case SCREEN_CALIBRATE:
            memcpy(Lcd.Row.Upper,CALIBRATION_SCREEN_UPPER,sizeof(CALIBRATION_SCREEN_UPPER)-1);
            memcpy(Lcd.Row.Lower,CALIBRATION_SCREEN_LOWER,sizeof(CALIBRATION_SCREEN_LOWER)-1);
            break;

        case SCREEN_OFFSETS:
            if(!ScreenType)
                memcpy(Lcd.Row.Upper,OFFSETS_MSG,sizeof(OFFSETS_MSG)-1);
            else
            {
                u16 Offset=METERING_s32GetOffsetValue(CurrentScreen.Sub);
                u8 Ter;
                Ter=sprintf((char*)Lcd.Row.Upper,"Ch%d",CurrentScreen.Sub+1);
                Lcd.Row.Upper[Ter]=' ';
                Ter=sprintf((char*)Lcd.Row.Lower,"%duA",Offset);
                Lcd.Row.Lower[Ter]=' ';
            }
            break;

    }


}
