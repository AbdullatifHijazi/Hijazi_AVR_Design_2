/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   11 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _APP_04_USB_USB_PRIVATE_H_
#define _APP_04_USB_USB_PRIVATE_H_




machine_t USB_Machine ;



FSM_STATE(USB_FrameHandling);

static void USB_voidNewFrameReceivedHandler(u8 Copy_u8Event,u8 Copy_u8Arg);


#endif /* 01_APP_04_USB_USB_PRIVATE_H_ */
