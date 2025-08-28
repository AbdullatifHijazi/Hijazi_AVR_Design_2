/***************************************************************************
     Author   :   Abdelrahman-Moussa
     Date     :   01 JULY 2023
     Version  :   V1.0
***************************************************************************/

#ifndef _APP_03_PERIODICSTORING_PS_PRIVATE_H_
#define _APP_03_PERIODICSTORING_PS_PRIVATE_H_


#define     RECORD_FORMATION        "%d:%d:%d,%d,%ld,%ld,%ld,%ld,%ld,%ld,%ld\r\n"


typedef struct
{
    u8 SdCardStatus :   1   ;

}PS_Status_t;

PS_Status_t Ps_Status;

FATFS FatFs;

FIL File;

TCHAR Filename[11];

TCHAR Record[70];

void PS_voidCreateFile(void);

void PS_voidStoreRecord(u16 voltage,s32 Readings[]);

FSM_STATE(PS_Active);

FSM_STATE(PS_Idle);

#endif /* 01_APP_03_PERIODICSTORING_PS_PRIVATE_H_ */
