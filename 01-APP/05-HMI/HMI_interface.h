/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   11 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _APP_05_HMI_HMI_INTERFACE_H_
#define _APP_05_HMI_HMI_INTERFACE_H_



machine_t HMI ;

#define     EV_BUTTON                       EVENT(USER,1)
#define     EV_UPDATE_READINGS              EVENT(USER,2)
#define     EV_TIMEOUT                      EVENT(USER,3)
#define     EV_DEFAULT_BACK                 EVENT(USER,4)


#define     UP_BUTTON                       1
#define     DOWN_BUTTON                     2
#define     UP_BUTTON_LONG                  3
#define     DOWN_BUTTON_LONG                4




void HMI_voidInit(void);

#endif /* 01_APP_05_HMI_HMI_INTERFACE_H_ */
