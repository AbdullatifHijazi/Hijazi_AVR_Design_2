/***************************************************************************
     Author   :   Abdelrahman-Moussa
     Date     :   01 JULY 2023
     Version  :   V1.0
***************************************************************************/

#ifndef _APP_03_PERIODICSTORING_PS_INTERFACE_H_
#define _APP_03_PERIODICSTORING_PS_INTERFACE_H_

machine_t PS;

#define     SD_CARD_EXIST              1
#define     SD_CARD_NOT_EXIST          0

#define     EV_PS_ACTIVATE      EVENT(USER,1)
#define     EV_PS_IDLE          EVENT(USER,2)
#define     EV_PS_RECORD        EVENT(USER,3)


void PS_voidInit(void);

inline u8 PS_u8GetSdCardStatus(void);

inline u8 PS_u8GetPsStatus(void);

#endif /* 01_APP_03_PERIODICSTORING_PS_INTERFACE_H_ */
