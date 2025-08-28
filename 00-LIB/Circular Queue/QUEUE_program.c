/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   08 Aug 2022                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/*Include libraries*/
#include  "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include  "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include  "../../00-LIB/Uitles/UTILES.h"

/* Including own driver header files */
#include    <QUEUE_interface.h>
#include    <QUEUE_private.h>
#include    <QUEUE_config.h>




#if (QUEUE_LENGTH==QLENGTH_1)
#define     QUEUE_SHIFT     0

#elif(QUEUE_LENGTH==QLENGTH_2)
#define     QUEUE_SHIFT     1

#elif(QUEUE_LENGTH==QLENGTH_4)
#define     QUEUE_SHIFT     2

#elif(QUEUE_LENGTH==QLENGTH_8)
#define     QUEUE_SHIFT     3

#elif(QUEUE_LENGTH==QLENGTH_16)
#define     QUEUE_SHIFT     4

#elif(QUEUE_LENGTH==QLENGTH_32)
#define     QUEUE_SHIFT     5

#elif(QUEUE_LENGTH==QLENGTH_64)
#define     QUEUE_SHIFT     6

#elif(QUEUE_LENGTH==QLENGTH_128)
#define     QUEUE_SHIFT     7

#endif



void QUEUE_voidPush(QUEUE_Type* Copy_ptrQueue,u32 Copy_u32Value)
{
    u8 i=0;
    u64 average=0;
    Copy_ptrQueue->Qelement[Copy_ptrQueue->Qindex]=Copy_u32Value;
    for(i=0;i<QUEUE_LENGTH;i++)
        average+=(Copy_ptrQueue->Qelement[i]);
    Copy_ptrQueue->Qaverage=average>>QUEUE_SHIFT;
    Copy_ptrQueue->Qindex++;
    if(Copy_ptrQueue->Qindex == QUEUE_LENGTH)
        Copy_ptrQueue->Qindex=0;

}
void QUEUE_voidReset(QUEUE_Type* Copy_ptrQueue)
{
    Copy_ptrQueue->Qindex=0;
    Copy_ptrQueue->Qaverage=0;
    u8 i=0;
    for(i=0;i<QUEUE_LENGTH;i++)
    {
        Copy_ptrQueue->Qelement[i]=0;
    }
}



//    Copy_ptrQueue->Qaverage = (Copy_ptrQueue->Qaverage) +
//                              (Copy_u32Value >> QUEUE_SHIFT)-
//                              ((Copy_ptrQueue->Qelement[Copy_ptrQueue->Qindex]) >> QUEUE_SHIFT);
