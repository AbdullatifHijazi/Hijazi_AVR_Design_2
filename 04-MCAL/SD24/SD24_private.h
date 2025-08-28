/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   5 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_SD24_SD24_PRIVATE_H_
#define _MCAL_SD24_SD24_PRIVATE_H_


/*FLASH_INFO_C              (u8*) 0x1880*/
#define     SD24_OFFSETS_BASE_ADDRESS       0x1880


static void (*SD24_INTERRUPT_PTR)(u8,s32,u8)={NULLPTR};

SD24_t SD24_Offset;

static u32 SD24_Coefficient[SD24_NO_CHANNELS];

#define     SD24_VOLTAGE_REF        1160000
#define     SD24_RESOLUTION         16777216

#endif /* 04_MCAL_SD24_SD24_PRIVATE_H_ */
