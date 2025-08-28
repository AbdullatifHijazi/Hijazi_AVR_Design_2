/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   22 FEB 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/


/*Including Libraries*/
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include    <msp430.h>


/*including own driver libraries*/
#include    "CRC_interface.h"
#include    "CRC_private.h"
#include    "CRC_config.h"



inline static void CRC_voidReset(void)
{
    /*writing to the CRC init and result register initializes the module */
    CRCINIRES = 0xFFFF ;
}

inline static void CRC_voidSet8BitDataReverse(u8 Copy_u8Data)
{
    /*Writing to the data in register */
    CRCDIRB_L = Copy_u8Data;
}

inline static u8 CRC_u8Get8BitData(void)
{
    return CRCINIRES_L;
}

inline static void CRC_voidSet16BitDataReverse(u16 Copy_u8Data)
{
    /*Writing to the data in register */
    CRCDI = Copy_u8Data;
}

inline static u16 CRC_u16Get16BitData(void)
{
    return CRCINIRES;
}

u8 CRC_u8Calculate8BitArray(u8* Copy_ptrData,u8 Copy_u8Length)
{
    u8 Local_u8Index=0,Local_u8CRC=0;
    /*Clear any previous Data in the result register*/
    CRC_voidReset();
    /*passing the element of the array passed to the register until we reach the end */
    for(Local_u8Index = 0 ; Local_u8Index < Copy_u8Length ; Local_u8Index++)
        CRC_voidSet8BitDataReverse(Copy_ptrData[Local_u8Index]);
    /*Get the result of the CRC from the result register and return it */
    Local_u8CRC = CRC_u8Get8BitData() ;
    return Local_u8CRC;

}

u16 CRC_u16Calculate16BitArray(u16* Copy_ptrData,u8 Copy_u8Length)
{
    u8 Local_u8Index=0,temp=0;
    u16 Local_u16CRC=0;
    /*Clear any previous Data in the result register*/
    CRC_voidReset();
    /*passing the element of the array passed to the register until we reach the end */
    for(Local_u8Index = 0 ; Local_u8Index < Copy_u8Length ; Local_u8Index++)
    {
        temp = Copy_ptrData[Local_u8Index];
        CRC_voidSet16BitDataReverse(temp);
    }
    /*Get the result of the CRC from the result register and return it */
    Local_u16CRC = CRC_u16Get16BitData() ;
    return Local_u16CRC;

}
