/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   2 May 2022                                                */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _SERVICES_SERIAL_SERIAL_PRIVATE_H_
#define _SERVICES_SERIAL_SERIAL_PRIVATE_H_

typedef struct
{
    u8 TxStatus         :   1   ;
    u8 RxStatus         :   1   ;
    u8 RxTimeout        :   1   ;
    u8 RxBufferFull     :   1   ;
    u8 ReceivingState   :   2   ;
}SerialStatus;


typedef struct
{
   u8 TxBuffer[SERIAL_BUFFER_SIZE];
   u8 RxBuffer[SERIAL_BUFFER_SIZE];
   volatile u8 RxIndex;
   volatile u8 TxIndex;
   SerialStatus Status ;

}SerialUutStruct;

static void (*FrameReceivedHandler)(u8,u8) ;



TimerHandle_t TimeoutTimerHandle;

static SerialUutStruct UART3_Data;

#define     WAITING_FOR_FRAME_START                 0
#define     WAITING_FOR_DATA                        1
#define     INDEX_OF_FRAME_START_HAD_BEEN_REACHED   3


#define     MESSAGE_ID_INDEX                        0
#define     CRC_INDEX                               (UART3_Data.RxIndex-2)








#define     PACKET_SYNC1        'A'
#define     PACKET_SYNC2        'T'
#define     PACKET_SYNC3        '+'

#define     FRAME_START         "AT+"
#define     FRAME_END           "\r\n"

#define     LF                          '\n'
#define     CR                          '\r'
#define     STRING_TERMINATION          '\0'


static void SERIAL_voidReceivigHandler(u8 Copy_u8ReceivedChar) ;

static void SERIAL_voidSendingHandler()  ;

static void SERIAL_voidReceivingTimeout(TimerHandle_t Timer);

#endif /* _SERVICES_SERIAL_SERIAL_PRIVATE_H_ */
