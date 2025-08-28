/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   09 Aug 2022                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/


#include    <STD_TYPES.h>
#include    <BIT_MATH.h>


#include    <ARRAY_interface.h>




u32 ARRAY_u32Max(u32* Copy_ptrArray,u8 Copy_u8Length)
{
    u32 Local_u32Max = 0 ;
    u8  Local_u8Counter = 0 ;
    for(Local_u8Counter = 0 ; Local_u8Counter < Copy_u8Length ; Local_u8Counter++ )
    {
        if(Copy_ptrArray[Local_u8Counter] > Local_u32Max )
            Local_u32Max = Copy_ptrArray[Local_u8Counter] ;
    }
    return Local_u32Max;
}

u32 ARRAY_u32Min(u32* Copy_ptrArray,u8 Copy_u8Length)
{
    u32 Local_u32Min = 0 ;
    u8  Local_u8Counter = 0 ;
    for(Local_u8Counter = 0 ; Local_u8Counter < Copy_u8Length ; Local_u8Counter++ )
    {
        if(Copy_ptrArray[Local_u8Counter] < Local_u32Min )
            Local_u32Min = Copy_ptrArray[Local_u8Counter] ;
    }
    return Local_u32Min;
}

u32 ARRAY_u32Average(u32* Copy_ptrArray,u8 Copy_u8Length)
{
    u32 Local_u32Average = 0 ;
    u8  Local_u8Counter = 0 ;
    for(Local_u8Counter = 0 ;Local_u8Counter < Copy_u8Length ; Local_u8Counter++)
        Local_u32Average += Copy_ptrArray[Local_u8Counter];
    Local_u32Average /= Copy_u8Length;
    return Local_u32Average;

}

u32 ARRAY_u32Extereme(u32* Copy_ptrArray,u8 Copy_u8Length)
{
    u32 Local_u32Extereme = 0 ;
    Local_u32Extereme = ARRAY_u32Max(Copy_ptrArray,Copy_u8Length);
    if(Local_u32Extereme > 0xFF000000)
        Local_u32Extereme = ARRAY_u32Min(Copy_ptrArray,Copy_u8Length);
    return Local_u32Extereme ;

}
