/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   9 APRIL 2023                                              */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _SERVICES_SWT_SWT_PRIVATE_H_
#define _SERVICES_SWT_SWT_PRIVATE_H_


static void SWT_voidHandler(void);


SWT_Type* TimerQueue[SWT_QUEUE_LENGTH];

u64 SWT_Ticks;

#endif /* 02_SERVICES_SWT_SWT_PRIVATE_H_ */
