/***************************************************************************
     Author   :   Abdelrahman-Moussa
     Date     :   01 JULY 2023
     Version  :   V1.0
***************************************************************************/

/*Include Libraries*/
#include <01-APP/11-PeriodicStoring/PS_config.h>
#include <01-APP/11-PeriodicStoring/PS_interface.h>
#include <01-APP/11-PeriodicStoring/PS_private.h>
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include    <stdio.h>
#include    <string.h>
#include    <inttypes.h>

/*Include MCAL Layer*/
#include    "../../04-MCAL/RTC/RTC_interface.h"


/*Include HAL Layer*/
#include    <ff.h>
#include    <diskio.h>
#include    <mmc.h>


/*Include Service layer*/
#include    <FreeRTOS.h>
#include    <task.h>
#include    <queue.h>
#include    <timers.h>
#include    <SWT_interface.h>
#include    <FSM_interface.h>


/*Include Application Layer*/
#include    <SystemConfiguration.h>
#include    <METERING_interface.h>
#include    <USB_interface.h>
#include    <HMI_interface.h>


/*Include Own module header files*/

/***************************************************************************
 *
 * Function Name :  PS_voidInit
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function is meant to initialize the Periodic
 *                  Storing Module.
 *
 ***************************************************************************/
void PS_voidInit(void)
{
    /*Create the state machine task of the storing*/
    FSM_voidCreateMachine(&PS,
                          PS_TASK_PRIORITY,
                          PS_STACK_DEPTH,
                          PS_Idle,
                          "PS");
    /*Initialize SPI Port */
   disk_initialize(0);
   if(detectCard())
   {
       FRESULT res =  f_mount(0, &FatFs);
       Ps_Status.SdCardStatus = SD_CARD_EXIST;
   }

}

/***************************************************************************
 *
 * Function Name :  PS_Idle
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Private
 *--------------------------------------------------------------------------
 * Description   :  this function is meant to deal with the module in the
 *                  idle mode.
 *
 ***************************************************************************/
FSM_STATE(PS_Idle)
{
    switch(EVENT_ID)
    {
        case EV_ENTER:
            break;

        case EV_RTC_SEC:
            break;

        case EV_RTC_MIN:
            break;

        case EV_PS_ACTIVATE:
            if(Ps_Status.SdCardStatus)
            {
                PS_voidCreateFile();
                FSM_TRANSITION(PS_Active);
            }





    }
}
/***************************************************************************
 *
 * Function Name :  PS_Active
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Private
 *--------------------------------------------------------------------------
 * Description   :  this function is meant to deal with the module in the
 *                  active mode.
 *
 ***************************************************************************/
FSM_STATE(PS_Active)
{
    switch(EVENT_ID)
    {
        case EV_ENTER:
//            f_open(&File, Filename , FA_WRITE);
            break;

        case EV_RTC_SEC:
            break;

        case EV_RTC_MIN:
            break;

        case EV_PS_RECORD:
        {
             PS_voidStoreRecord(METERING_voidGetSupplyVoltage(),
                                METERING_voidGetAllChannelsAverage());

        }
            break;
        case EV_PS_IDLE:
            f_close(&File);
            FSM_TRANSITION(PS_Idle);



    }
}
/***************************************************************************
 *
 * Function Name :  PS_u8GetSdCardStatus
 * Parameters    :  None.
 * Return        :  u8->status of SD card : SD_CARD_EXIST - SD_CARD_NOT_EXIST.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function returns the status of the SD card .
 *
 ***************************************************************************/
inline u8 PS_u8GetSdCardStatus(void)
{
    return Ps_Status.SdCardStatus;
}
/***************************************************************************
 *
 * Function Name :  PS_u8GetPsStatus
 * Parameters    :  None.
 * Return        :  u8->status of SD card : SD_CARD_EXIST - SD_CARD_NOT_EXIST.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function returns the status of PS module.
 *
 ***************************************************************************/
inline u8 PS_u8GetPsStatus(void)
{
//    return PS.State == PS_Active;
    return 0 ;
}
/***************************************************************************
 *
 * Function Name :  PS_voidCreateFile
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Private
 *--------------------------------------------------------------------------
 * Description   :  this function create the working file.
 *
 ***************************************************************************/
void PS_voidCreateFile(void)
{
    Calendar CreationDateTime;
    /*Get the date and time to create the file with it*/
    RTC_voidGetDateTime(&CreationDateTime);
    sprintf(Filename,"B%d%d%d.csv",CreationDateTime.DayOfMonth,CreationDateTime.Month,(CreationDateTime.Year % 1000) );
    FRESULT Result = f_open(&File, Filename, FA_CREATE_NEW);
    u32 Bytes_Number;
    if(Result == FR_OK)
    {
      u8 Local_HeaderText[]= "TIME,V,I1,I2,I3,I4,I5,I6,I7\r\n" ;
      Result = f_open(&File, Filename, FA_WRITE);
      /*Write it in the begging of the file */
      Result=f_write(&File,Local_HeaderText , sizeof(Local_HeaderText), (uint16_t*)&Bytes_Number);
      /*close the file after writing*/
      Result=f_close(&File);
    }
    else if (Result == FR_EXIST)
    {
        /*make a break between new readings and old ones */
       u8 Local_HeaderTextBreak[]= "\r\n\r\n-,-,-,-,-,-,-,-,\r\n\r\n" ;
       /*seek into the end of the file */
       Result = f_open(&File, Filename, FA_WRITE);
       Result=f_lseek(&File, File.fsize);
       /*write the break to the file */
       Result=f_write(&File,Local_HeaderTextBreak , sizeof(Local_HeaderTextBreak), (uint16_t*)&Bytes_Number);
       /*close the file after reading to avoid corrupting the file */
       Result=f_close(&File);
    }

}
/***************************************************************************
 *
 * Function Name :  PS_voidStoreRecord
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Private
 *--------------------------------------------------------------------------
 * Description   :  this function returns the status of the SD card .
 *
 ***************************************************************************/
void PS_voidStoreRecord(u16 voltage,s32 Readings[])
{
    uint16_t RecordSize;
    time CaptureTime;
    //uint16_t BytesNumber;
    RTC_voidGetTime(&CaptureTime);
    /*!TODO: remove Sprintf and use a local format function*/
    RecordSize = sprintf(Record,RECORD_FORMATION,CaptureTime.HOUR,CaptureTime.MIN,CaptureTime.SEC,voltage,
            Readings[0],Readings[1],
            Readings[2],Readings[3],
            Readings[4],Readings[5],
            Readings[6]);
    FRESULT Result = f_open(&File, Filename, FA_WRITE);
    /*Takes too long time*/
    Result= f_lseek(&File, File.fsize);
    Result= f_write(&File, Record, RecordSize, &RecordSize);
    Result=f_close(&File);
}
/***************************************************************************
 *
 * Function Name :  PS_u8CreateRecord
 * Parameters    :  None.
 * Return        :  size of record.
 * Scope         :  Private
 *--------------------------------------------------------------------------
 * Description   :  this function returns the status of the SD card .
 *
 ***************************************************************************/
u8 PS_u8CreateRecord(time* Time,u16 voltage,s32 Readings[])
{
    u8 RecordSize=0;

    return RecordSize;
}
