/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   08 Aug 2022                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _LIB_CIRCULAR_QUEUE_QUEUE_INTERFACE_H_
#define _LIB_CIRCULAR_QUEUE_QUEUE_INTERFACE_H_

typedef struct
{
    u8  Qindex;
    u32 Qaverage;
    u32 Qelement[64];

}QUEUE_Type;

void QUEUE_voidPush(QUEUE_Type* Copy_ptrQueue,u32 Copy_u32Value);
void QUEUE_voidReset(QUEUE_Type* Copy_ptrQueue);


#endif /* 00_LIB_CIRCULAR_QUEUE_QUEUE_INTERFACE_H_ */
