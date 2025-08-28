/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   11 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _APP_04_USB_USB_INTERFACE_H_
#define _APP_04_USB_USB_INTERFACE_H_



#define     EV_NEW_FRAME_RECEIVED       EVENT(USER,0)
#define     EV_WRONG_CRC                EVENT(USER,1)
#define     EV_RECEIVING_TIMEOUT        EVENT(USER,2)

#define     MESSAGE_ID01                 1
#define     MESSAGE_ID02                 2
#define     MESSAGE_ID03                 3
#define     MESSAGE_ID04                 4
#define     MESSAGE_ID05                 5
#define     MESSAGE_ID06                 6
#define     MESSAGE_ID07                 7
#define     MESSAGE_ID08                 8
#define     MESSAGE_ID09                 9
#define     MESSAGE_ID10                10
#define     MESSAGE_ID11                11
#define     MESSAGE_ID12                12
#define     MESSAGE_ID13                13
#define     MESSAGE_ID14                14
#define     MESSAGE_ID15                15
#define     MESSAGE_ID16                16
#define     MESSAGE_ID17                17
#define     MESSAGE_ID18                18
#define     MESSAGE_ID19                19
#define     MESSAGE_ID20                20



#define     START_MESSAGE                       MESSAGE_ID01
#define     RTC_CALIBRATE_MESSAGE               MESSAGE_ID02
#define     METERING_CALIBRATE_MESSAGE          MESSAGE_ID03
#define     IMAGE_TRANSFER_MESSAGE              MESSAGE_ID04






void USB_voidInit(void);


#endif /* 01_APP_04_USB_USB_INTERFACE_H_ */
