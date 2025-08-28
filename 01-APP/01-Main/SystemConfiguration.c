/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   17 JUL 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/*Include Libraries*/
#include    <STD_TYPES.h>
#include    <UTILES.h>
#include    <BIT_MATH.h>
#include    <stdio.h>
#include    <string.h>


/*Include MCAL Layer*/
#include    <FlashCTL_interface.h>
#include    <RTC_interface.h>
#include    <SD24_interface.h>

/*Include HAL layer */


/*Include Service Layer*/
#include    <FreeRTOS.h>
#include    <task.h>
#include    <queue.h>
#include    <timers.h>
#include    <SWTIMER_interface.h>
#include    <FSM_interface.h>


/*Include Application Layer*/
#include    <METERING_interface.h>
#include    <USB_interface.h>
#include    <PS_interface.h>

/*Include Own module header files*/
#include    <SystemConfiguration.h>

typedef struct
{
    SD24_t      CH_OFFSETS   ;   /*28 bytes*/
    u16         CH_Burdens[7]   ;   /*14 bytes*/
    Calendar    DateTime        ;   /*8 bytes*/


}C_SectorInfoConfig_t;

#define     INFO_C_CONFIG       ((C_SectorInfoConfig_t*)0x1880)




/***************************************************************************
 *
 * Function Name :  SYSCONFIG_voidStore
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function Store the configuration in flash.
 *
 ***************************************************************************/
void SYSCONFIG_voidStore(void)
{
    Calendar CurrentDateTime;
    SD24_t StoredOffsets;
    u16* BurdensArr;
    memcpy(&StoredOffsets,&INFO_C_CONFIG->CH_OFFSETS,sizeof(SD24_t));
    BurdensArr = METERING_u16ptrGetBurdensValue();
    FlashCtl_eraseSegment(FLASH_INFO_C);
    RTC_voidGetDateTime(&CurrentDateTime);
    FlashCtl_write8((u8*)&StoredOffsets,(u8*) &INFO_C_CONFIG->CH_OFFSETS, sizeof(SD24_t));
    FlashCtl_write8((u8*)BurdensArr,(u8*) INFO_C_CONFIG->CH_Burdens, sizeof(INFO_C_CONFIG->CH_Burdens));
    FlashCtl_write8((u8*)&CurrentDateTime,(u8*) &INFO_C_CONFIG->DateTime, sizeof(Calendar));

}
/***************************************************************************
 *
 * Function Name :  SYSCONFIG_u8GetStoredDateTime
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function returns the stored date and time in flash.
 *
 ***************************************************************************/
Calendar* SYSCONFIG_GetStoredDateTime(void)
{
    return &(INFO_C_CONFIG->DateTime);
}
/***************************************************************************
 *
 * Function Name :  SYSCONFIG_u8GetStoredDateTime
 * Parameters    :  None.
 * Return        :  None.
 * Scope         :  Public
 *--------------------------------------------------------------------------
 * Description   :  this function returns the stored burdens in flash.
 *
 ***************************************************************************/
u16* SYSCONFIG_u16ptrGetStoredBurdens(void)
{
    return INFO_C_CONFIG->CH_Burdens;
}
