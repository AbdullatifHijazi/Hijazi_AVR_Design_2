/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   11 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/


/*Including Libraries APIs*/
#include <01-APP/11-PeriodicStoring/PS_interface.h>
#include    <STD_TYPES.h>
#include    <UTILES.h>
#include    <BIT_MATH.h>
#include    <stdio.h>
#include    <string.h>

/*Include MCAL APIs  */
#include    <SD24_interface.h>
#include    <ADC10_interface.h>
#include    <DMA_interface.h>
#include    <TIMERA_interface.h>

/*Include Service Layer APIs*/
#include    <FreeRTOS.h>
#include    <task.h>
#include    <queue.h>
#include    <timers.h>
#include    <FSM_interface.h>
#include    <SWTIMER_interface.h>

/*Include APP APIs*/
#include    <METERING_interface.h>
#include    <METERING_config.h>
#include    <METERING_private.h>



/*
 *
 *
 * */


/***************************************************************************
 *
 * Function Name :  MET_ACTIVE
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  State to Handle the Metering in the active state.
 *
 ***************************************************************************/
FSM_STATE(MET_ACTIVE)
{
   switch(EVENT_ID)
   {
       case EV_ENTER:
           //xTimerStart(ConverionTimer,portMAX_DELAY);
           SWTimer_voidStart();
           if(MetStatus.Calbrating != CHANNELS_CALIBRATED )
               MetStatus.Calbrating = CHANNELS_NOT_CALIBRATED ;
           break;

       case EV_SD_NEW_READING:
           /*!TODO : to calculate the current of all running channels */
           if(METERING_voidAvergeReadings() == AVERAGE_IS_READY)
           {
               /*!TODO : Send event to other tasks that a new reading is available*/
#if METERING_USE_CURRENT_OFFSET
              if(MetStatus.Calbrating == CHANNELS_NOT_CALIBRATED )
                  METERING_voidCalibrateCurrent();
              else
              {
                  Event_t activate={EV_PS_RECORD,0};
                  FSM_voidSendEvent(&PS, activate, FSM_NORMAL_EVENT);
              }
#endif
           }
           break;
       case EV_SUPPLY_READING:
           /*!TODO : To calculate the voltage of the supply */
           break;

       case EV_BATTERY_READING:
           /*!TODO : To calculate the voltage of the battery and send event to
            * to other modules if the battery level is under a defined threshold */
           if( BatteryVoltage < BATTERY_LOW_LIMIT )
           {
               /*TODO:stop the timer and send event HMI*/
               FSM_TRANSITION(MET_IDLE);
           }
           MetStatus.CheckBattery = 0;
           break;

       case EV_RTC_MIN:
           /*!TODO: To start the ADC to check the battery level */
           /*Check the supply battery*/
           MetStatus.CheckBattery = 1;
           break;

       case EV_RTC_SEC:
           break;

       case EV_GO_IDLE:
           /*!TODO: To make a transition to the idle state */
           break;

       case EV_STOP:
           break;

       case EV_CALIBRATE:
           MetStatus.Calbrating = CHANNELS_NOT_CALIBRATED;
           SD24_voidStopConverterConversion(RunningConverter);
           RunningConverter=SD24_B_CONVERTER_0;
           CalibratingRate=0;
           AvergingRate = 0 ;
           memset(&Metering_Average, 0, sizeof(SD24_t));
           memset(&Metering_LiveReading,0,sizeof(SD24_t));
           memset(&Metering_Offsets,0,sizeof(Offset_t));
           break;

       default:
           break;

   }
}

/***************************************************************************
 *
 * Function Name :  MET_IDLE
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  State to Handle the Metering in the Idle state.
 *
 ***************************************************************************/
FSM_STATE(MET_IDLE)
{
    switch(EVENT_ID)
    {
        case EV_ENTER:

            break;
        case EV_RTC_SEC:
            /*!TODO:to check all the idle channels if the battery reading is higher than the
             * threshold. */
            break;

        case EV_RTC_MIN:
            /*!TODO: To check the status of the battery if it reached the threshold
             * for turning on the metering again.*/

        case EV_BATTERY_READING:
            /*!TODO: To check the battery reading is reached the threshold to make a transition
             * to the active */

            break;

        case EV_SD_NEW_READING:
            /*!TODO : To check the if there is change in the current consumption on any channel
             * to switch to active state.*/
            break;

        default:
            break;

    }
}
/***************************************************************************
 *
 * Function Name :  METERING_voidAvergeReadings
 * Parameters    :  None.
 * Return        :  u8 -> Status of the averaging.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function averaging the readings of SD24.
 *
 ***************************************************************************/
static u8 METERING_voidAvergeReadings(void)
{

    u8 Local_u8Status = AVERAGE_NOT_READY;
    AvergingRate++;
    if(AvergingRate == AVERGING_RATE)
    {
        AvergingRate = 0 ;
        u8 Local_u8Channel ;
        for( Local_u8Channel = 0 ; Local_u8Channel <SD24_NO_CHANNELS ;Local_u8Channel++ )
        {
            /*Averaging the past 32 readings*/
            Metering_Average.SD24_CH[Local_u8Channel]=
                      Metering_LiveReading.SD24_CH[Local_u8Channel]/ AVERGING_RATE ;
#if METERING_USE_CURRENT_OFFSET
            Metering_Average.SD24_CH[Local_u8Channel] -= Metering_Offsets[Local_u8Channel].Offset;
#endif
            /*Eliminate noisy readings */
            if(Metering_Average.SD24_CH[Local_u8Channel] <=POSITIVE_LIMIT &&
               Metering_Average.SD24_CH[Local_u8Channel] > NEGATIVE_LIMIT &&
               MetStatus.Calbrating == CHANNELS_CALIBRATED)
                    Metering_Average.SD24_CH[Local_u8Channel]=0;
            /*reset the Live readings to receive the upcoming average*/
            Metering_LiveReading.SD24_CH[Local_u8Channel]=0;
        }
        /*change the status to ready*/
        Local_u8Status=AVERAGE_IS_READY;
    }
    return Local_u8Status;

}

/***************************************************************************
 *
 * Function Name :  METERING_voidInit
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function Initialize the metering module.
 *
 ***************************************************************************/
void METERING_voidInit(void)
{

    /*Initialize the Sigma-Delta ADC*/
    SD24_voidInitAllConverters();
    /*Assign the burdens to the driver to calculate the current*/
    u16 BurdensArray[]={
                      SD24_CHANNEL_1_BURDEN,
                      SD24_CHANNEL_2_BURDEN,
                      SD24_CHANNEL_3_BURDEN,
                      SD24_CHANNEL_4_BURDEN,
                      SD24_CHANNEL_5_BURDEN,
                      SD24_CHANNEL_6_BURDEN,
                      SD24_CHANNEL_7_BURDEN
    };
    SD24_voidLoadBerdinsValues(BurdensArray);

    /*initialize the ADC and enable the interrupt and set the call back  */
    ADC10_voidInit();
    ADC10_voidEnableInterrupt(ADC10_COMPLETED_INTFLAG);
    ADC10_voidSetCallBack(METERING_voidADCHandler);


    /*!TODO : Configure TimerA to start the conversion each 50ms
     * or use software Timer .*/
    SWT_u8Create(&ConversionTimer,1,SWT_AUTORELOAD,METERING_voidStartConversion);
//    ConverionTimer =xTimerCreate(NULL,            /*Timer Name*/
//                                 pdMS_TO_TICKS(20),/*the timer fires each 50 Ms*/
//                                 pdTRUE,           /*the timer auto reload*/
//                                 NULL,               /*timer ID*/
//                                 METERING_voidStartConversion /*the function to be called when the timer fires*/
//    );

#ifdef METERING_BY_DMA
    /*Configure the DMA to transfer the SD24 data registers*/
    DMA_initParam MET_DMAInit= { DMA_CHANNEL_0,
                                 DMA_TRANSFER_REPEATED_BLOCK,
                                 2,
                                 DMA_TRIGGERSOURCE_13,
                                 DMA_SIZE_SRCWORD_DSTWORD,
                                 DMA_TRIGGER_RISINGEDGE
                                };
    DMA_voidChannelInit(&MET_DMAInit);
    /*Set the source address and destination address to the DMA*/
    DMA_voidSetDstAddress(DMA_CHANNEL_0,(u32)(&(Metering_Receiver.SD24.CH5)), DMA_DIRECTION_INCREMENT);
    DMA_voidSetSrcAddress(DMA_CHANNEL_0, (u32)&SD24BMEML4, DMA_DIRECTION_INCREMENT);
    /*Enable the transfers, interrupt and set the call back of the DMA interrupt*/
    DMA_voidEnableTransfers(DMA_CHANNEL_0);
    DMA_voidEnableInterrupt(DMA_CHANNEL_0);
    DMA_voidSetCallBack(DMA_CHANNEL_0,METERING_voidDMAHandler);

    SD24_voidConfigureDMATrigger(SD24_B_DMA_TRIGGER_IFG6);
#else
    /*assign the handler to FPTR */
        SD24_voidSetCallBack(METERING_voidSD24Handler);
        /*Enable the interrupt of all channels*/
        u8 Local_u8Channel;
        for( Local_u8Channel = 0 ; Local_u8Channel < SD24_NO_CHANNELS ; Local_u8Channel++ )
            SD24_voidEnableInterrupt(Local_u8Channel, SD24_B_CONVERTER_INTERRUPT);
#endif

    /*Create the state machine task */
    FSM_voidCreateMachine(&Metering,
                          METERING_PRIORITY,
                          METERING_STACK_DEPTH,
                          MET_ACTIVE,
                          "MET") ;


}

/***************************************************************************
 *
 * Function Name :  METERING_voidADCHandler
 * Parameters    :  Copy_u16ADCReading->ADC Reading obtained by the register
 *                  Copy_u8Channel -> the active channel.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function Handle the interrupt of the ADC.
 *
 ***************************************************************************/
static void METERING_voidADCHandler(u16 Copy_u16ADCReading,u8 Copy_u8Channel)
{
    /*According to the working ADC Channel we calculate the voltage*/
    switch(Copy_u8Channel)
    {
        case ADC_SUPPLY_BATTRY:
        {
            /*!TODO:To send an event to the machine that there is an new reading
             * of the supply battery*/
            BatteryVoltage = ( (u32)Copy_u16ADCReading * 500 ) >> 10 ; /*voltage divider -> 2 voltage reference -> 2.5 value is multiplied by 100*/
            const Event_t BatteryEvent={.Arg=EV_BATTERY_READING};
            FSM_voidSendEvent(&Metering, BatteryEvent, FSM_ISR_EVENT);
            break;
        }
        case ADC_METER_SUPPLY:
            /*!TODO:To Send an event to the machine that an new reading of the meter supply
             * has finished. */
            SupplyVoltage = ( (u32)Copy_u16ADCReading * 500 ) >> 10 ; /*voltage divider -> 2 voltage reference -> 2.5 value is multiplied by 100*/

            break;


    }

}
#ifdef METERING_BY_DMA
static void METERING_voidDMAHandler(void)
{
    /*!TODO : Send an event to the task that there is a new reading*/
    SD24_voidStopGroupConversion(SD24_B_GROUP1);
    SD24_voidCalculateChannelCurrent(&Metering_Receiver,Channels_Multi);
    const Event_t NewReading = {EV_SD_NEW_READING ,0};
    FSM_voidSendEvent(&Metering,NewReading, FSM_ISR_EVENT);

}
#endif
/***************************************************************************
 *
 * Function Name :  METERING_voidStartConversion
 * Parameters    :  None
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function Starts the conversion of the SD24 & ADC.
 *
 ***************************************************************************/
static void METERING_voidStartConversion(/*TimerHandle_t timer*/)
{
    /*!TODO : To start the conversion and and check for gain changing*/

    /*Check if there is a change of gain for any channels*/
#ifdef METERING_BY_DMA
    /*Start the conversion of the group of channels */
    SD24_voidStartGroupConversion(SD24_B_GROUP0);
#else

    /*Start conversion of the first converter*/
    SD24_voidStartConverterConversion(RunningConverter);
    if(RunningConverter ==SD24_B_CONVERTER_6 )
    {
        if(!MetStatus.CheckBattery)
            ADC10_voidStartChannelConversion(ADC_METER_SUPPLY);
        else
            ADC10_voidStartChannelConversion(ADC_SUPPLY_BATTRY);
        RunningConverter = SD24_B_CONVERTER_0;
    }
    else
        RunningConverter++;

#endif



}
/***************************************************************************
 *
 * Function Name :  METERING_voidSD24Handler
 * Parameters    :  Copy_u8Converter -> Active converter.
 *                  Copy_s32SD24Reading-> Value of the Register.
 *                  Copy_u8Gain-> the working gain.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function Handles the interrupts of the SD24 converters.
 *
 ***************************************************************************/
#ifndef METERING_BY_DMA
static void METERING_voidSD24Handler(u8 Copy_u8Converter,s32 Copy_s32SD24Reading,u8 Copy_u8Gain)
{
    /*calculate the current of the working channel*/
    SD24_voidCalculateChannelCurrent(&Copy_s32SD24Reading,Copy_u8Converter);
    /*Check the gain*/
    METERING_voidCheckGain(Copy_s32SD24Reading,Copy_u8Converter);
    /*assign the value to the live values of metering*/
    if( Copy_s32SD24Reading <(s32) POSITIVE_LIMIT &&
        Copy_s32SD24Reading > NEGATIVE_LIMIT &&
        MetStatus.Calbrating == CHANNELS_CALIBRATED )
        Copy_s32SD24Reading = 0;
    Metering_LiveReading.SD24_CH[Copy_u8Converter] += (s32)Copy_s32SD24Reading ;
    if(Copy_u8Converter == SD24_B_CONVERTER_6)
    {
        /*Send an event to the state machine that all converter are done*/
        const Event_t NewReading = {EV_SD_NEW_READING ,0};
        FSM_voidSendEvent(&Metering,NewReading, FSM_ISR_EVENT);
    }



}
#endif
/***************************************************************************
 *
 * Function Name :  METERING_voidCheckGain
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function Handles the interrupts of the SD24 converters.
 *
 ***************************************************************************/
static void METERING_voidCheckGain(s32 Copy_s32SD24Reading,u8 Copy_u8Converter)
{
    /*TODO:Checks the value of the measured channels if its higher than the
     *     limit of the gain 8 make a transition to gain 1 and vice versa*/
    switch(SD24_u8GetChannelGain(Copy_u8Converter))
    {
        case SD24_B_GAIN_8:
            if(Copy_s32SD24Reading >= METERING_GAIN_8_LIMIT)
                SD24_voidSetGain(Copy_u8Converter, SD24_B_GAIN_1);
            break;

        case SD24_B_GAIN_1 :
            if(Copy_s32SD24Reading < METERING_GAIN_8_LIMIT)
                SD24_voidSetGain(Copy_u8Converter, SD24_B_GAIN_8);
            break;
    }

}
/***************************************************************************
 *
 * Function Name :  METERING_voidCalibrateCurrent
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  private
 *--------------------------------------------------------------------------
 * Description   :  this function Calculates the offsets of the currents.
 *
 ***************************************************************************/
#if METERING_USE_CURRENT_OFFSET
static void METERING_voidCalibrateCurrent(void)
{
    CalibratingRate++;
    u8 Local_u8Channel;
    for( Local_u8Channel = 0 ; Local_u8Channel <SD24_NO_CHANNELS ;Local_u8Channel++ )
    {
        if(Metering_Average.SD24_CH[Local_u8Channel] > Metering_Offsets[Local_u8Channel].Average.Max)
            Metering_Offsets[Local_u8Channel].Average.Max =(s8)Metering_Average.SD24_CH[Local_u8Channel];
        if(Metering_Average.SD24_CH[Local_u8Channel] < Metering_Offsets[Local_u8Channel].Average.Min)
            Metering_Offsets[Local_u8Channel].Average.Min =(s8)Metering_Average.SD24_CH[Local_u8Channel];

    }
    if(CalibratingRate == CALIBRATING_RATE)
    {
        MetStatus.Calbrating = CHANNELS_CALIBRATED ;
        for( Local_u8Channel = 0 ; Local_u8Channel <SD24_NO_CHANNELS ;Local_u8Channel++ )
        {
            if(Metering_Offsets[Local_u8Channel].Average.Max == 0)
                Metering_Offsets[Local_u8Channel].Offset = Metering_Offsets[Local_u8Channel].Average.Min;
            else if (Metering_Offsets[Local_u8Channel].Average.Min == 0 )
                Metering_Offsets[Local_u8Channel].Offset = Metering_Offsets[Local_u8Channel].Average.Max;
            else
            {
                Metering_Offsets[Local_u8Channel].Offset=Metering_Offsets[Local_u8Channel].Average.Max +
                        Metering_Offsets[Local_u8Channel].Average.Min;
                Metering_Offsets[Local_u8Channel].Offset/=2;
            }

        }

    }


}
#endif
/***************************************************************************
 *
 * Function Name :  METERING_voidGetChannelAverage
 * Parameters    :  None.
 * Return        :  average of current on required channel.
 * Scope         :  public
 *--------------------------------------------------------------------------
 * Description   :  this function returns the value of the average on channel.
 *
 ***************************************************************************/
s32 METERING_voidGetChannelAverage(u8 Copy_u8Channel)
{
    return Metering_Average.SD24_CH[Copy_u8Channel];
}
s32* METERING_voidGetAllChannelsAverage(void)
{
    return Metering_Average.SD24_CH;
}
/***************************************************************************
 *
 * Function Name :  METERING_voidGetSupplyVoltage
 * Parameters    :  None.
 * Return        :  Voltage of supply.
 * Scope         :  public
 *--------------------------------------------------------------------------
 * Description   :  this function returns the value of Voltage of supply.
 *
 ***************************************************************************/
u16 METERING_voidGetSupplyVoltage(void)
{
    return SupplyVoltage;
}
/***************************************************************************
 *
 * Function Name :  METERING_u16GetBurdenValue
 * Parameters    :  No channel that its burden is required .
 * Return        :  Value of the burden.
 * Scope         :  public
 *--------------------------------------------------------------------------
 * Description   :  this function returns the value of channel burden.
 *
 ***************************************************************************/
u16 METERING_u16GetBurdenValue(u8 Copy_u8Channel)
{
    const u16 Burdens[]={
                         SD24_CHANNEL_1_BURDEN ,
                         SD24_CHANNEL_2_BURDEN ,
                         SD24_CHANNEL_3_BURDEN ,
                         SD24_CHANNEL_4_BURDEN ,
                         SD24_CHANNEL_5_BURDEN ,
                         SD24_CHANNEL_6_BURDEN ,
                         SD24_CHANNEL_7_BURDEN
    };
    return Burdens[Copy_u8Channel];
}
/***************************************************************************
 *
 * Function Name :  METERING_s16GetOffsetValue
 * Parameters    :  No channel that its burden is required .
 * Return        :  Value of the channel offset.
 * Scope         :  public
 *--------------------------------------------------------------------------
 * Description   :  this function returns the value of channel offset.
 *
 ***************************************************************************/
s16 METERING_s32GetOffsetValue(u8 Copy_u8Channel)
{
    return Metering_Offsets[Copy_u8Channel].Offset;
}
