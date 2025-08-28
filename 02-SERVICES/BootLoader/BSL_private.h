/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   12 July 2022                                              */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _SERVICES_BOOTLOADER_BSL_PRIVATE_H_
#define _SERVICES_BOOTLOADER_BSL_PRIVATE_H_


#define     NEW_LINE_TERMINATION           '\n'
#define     RECOR_START                    ':'

#define     RECORD_START_INDEX              0
#define     RECORD_BYTE_COUNT               1
#define     RECORD_TYPE_INDEX               4


#define     INTEL_HEX_END_RECORD           0x01
#define     INTEL_HEX_DATA_RECORD          0x00

#define     IMAGE_IS_PROCESSING            2
#define     IMAGE_IS_READY                 1
#define     IMAGE_IS_NOT_READY             0

#define     PASSWORD_LENGTH                7
#define     BSL_IMAGE_ADDRESS              FLASH_BANK_3
#define     BSL_ADDRESS                    /*(u8*)*/ 0xC000



static           u8  BSL_Frame[80]   ;
static volatile  u8  BSL_Frame_Index ;
static const     u8  BSL_Password[7]= "AT+BSL\n" ;
static           u8  Image_Status;
static           u16 Image_Length;
static           u8* Flash_ptr  ;




static void voidUartHandler(u8 Copy_u8ReceivedChar);
/*static*/ u8   u8ValidateFrame(u8* Copy_PtrFrame , u8 Copy_u8Length);

#endif /* 02_SERVICES_BOOTLOADER_BSL_PRIVATE_H_ */
