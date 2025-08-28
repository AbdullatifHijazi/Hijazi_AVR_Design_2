/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   2 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef APPLICATION_SERIAL_SERIAL_INTERFACE_H_
#define APPLICATION_SERIAL_SERIAL_INTERFACE_H_


#define         SERIAL_OPERATION_FAILED         0x00
#define         SERIAL_FRAME_IS_PROCEEDED       0x01

#define         SERIAL_IS_BUSY                  1
#define         SERIAL_IS_AVAILABILE            0

#define         RECEIVING_IN_PROGRESS           1
#define         RECEIVING_IS_IDLE               0

#define         TIMEOUT_OCCURRED                1
#define         TIMEOUT_NOT_OCCURRED            0


#define         SERIAL_NEW_FRAME                0
#define         SERIAL_WRONG_CRC                1
#define         SERIAL_RECEIVING_TIMEOUT        2



void SERIAL_voidInit(void);

inline u8 SERIAL_u8CheckReceiving(void);

inline u8 SERIAL_u8CheckSendingAvailability(void);

u8 SERIAL_u8SendFrameAsynch(u8 Copy_ptrFrame[]);

u8* SERIAL_u8ptrGetReceivingBuffer(void) ;

void SERIAL_voidSetReceivedFrameCallback(void (*Copy_Fptr)(u8,u8));



#endif /* APPLICATION_SERIAL_SERIAL_INTERFACE_H_ */
