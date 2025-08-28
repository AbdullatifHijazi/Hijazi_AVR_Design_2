/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   9 July 2022                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/*Including Libraries*/
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

/*Including TI Header file for Registers */
#include    <msp430.h>

/*Including Own Driver header files*/
#include    "FlashCTL_interface.h"
#include    "FlashCTL_private.h"
#include    "FlashCTL_config.h"



void FlashCtl_eraseSegment ( u8 *flash_ptr)
{
    //Clear Lock bit
    FCTL3 = FWKEY;

    //Set Erase bit
    FCTL1 = FWKEY + ERASE;

    //Dummy write to erase Flash seg
    *flash_ptr = 0;

    //test busy
    while (FCTL3 & BUSY) ;

    //Clear ERASE bit
    FCTL1 = FWKEY;

    //Set LOCK bit
     FCTL3 = FWKEY + LOCK;

}

void FlashCtl_eraseBank ( u8 *flash_ptr)
{
    u16 interruptState;

    //Clear Lock bit
    FCTL3 = FWKEY;

    while (FCTL3 & BUSY);

    //FLASH34 errata: no concurrent access to flash bank while erasing
    interruptState = __get_interrupt_state();
    __disable_interrupt();
    __no_operation();

    //Set MERAS bit
    FCTL1 = FWKEY + MERAS;

    //Dummy write to erase Flash seg
    *flash_ptr = 0;

    //test busy
    while (FCTL3 & BUSY);

    //FLASH34 errata
    //Re-enable interrupt state to whatever it was before
    if (interruptState & GIE)
    {
        __enable_interrupt();
    }

    //Clear MERAS bit
    FCTL1 = FWKEY;

    //Set LOCK bit
    FCTL3 = FWKEY + LOCK;
}

void FlashCtl_performMassErase ( u8 *flash_ptr)
{
    //Clear Lock bit
    FCTL3 = FWKEY;
    
    while( FCTL3 & BUSY) ;

    //Set MERAS bit
    FCTL1 = FWKEY + MERAS + ERASE;

    //Dummy write to erase Flash seg
    *flash_ptr = 0;

    //test busy
    while( FCTL3 & BUSY) ;

    //Clear MERAS bit
    FCTL1 = FWKEY;

    //Set LOCK bit
    FCTL3 = FWKEY + LOCK;
}

u8 FlashCtl_performEraseCheck (u8 *flash_ptr , u16 numberOfBytes )
{
    u16 i;

    for (i = 0; i < numberOfBytes; i++)
    {
        //was erasing successfull?
        if ((*(flash_ptr + i)) != 0xFF){
            return ( 0) ;
        }
    }
    return ( 1) ;
}

void FlashCtl_write8 (u8 *data_ptr,u8 *flash_ptr,u16 count)
{
    //Clear Lock bit
    FCTL3 = FWKEY;

    //Enable byte/word write mode
    FCTL1 = FWKEY + WRT;

    while (count > 0)
    {
        //test busy
        while (FCTL3 & BUSY) ;

        //Write to Flash
        *flash_ptr++ = *data_ptr++;
        count--;
    }

    //Clear WRT bit
    FCTL1 = FWKEY;

    //Set LOCK bit
    FCTL3 = FWKEY + LOCK;
}

void FlashCtl_write16 (u16 *data_ptr,u16 *flash_ptr,u16 count)
{
    //Clear Lock bit
    FCTL3 = FWKEY;

    //Enable byte/word write mode
    FCTL1 = FWKEY + WRT;

    while (count > 0)
    {
        //test busy
        while( FCTL3 & BUSY) ;

        //Write to Flash
        *flash_ptr++ = *data_ptr++;
        count--;
    }

    //Clear WRT bit
    FCTL1 = FWKEY;

    //Set LOCK bit
    FCTL3 = FWKEY + LOCK;
}

void FlashCtl_write32 (u32 *data_ptr,u32 *flash_ptr,u16 count)
{
    //Clear Lock bit
    FCTL3 = FWKEY;

    //Enable long-word write
    FCTL1 = FWKEY + BLKWRT;

    while (count > 0)
    {
        //test busy
        while( FCTL3 & BUSY) ;

        //Write to Flash
        *flash_ptr++ = *data_ptr++;

        count--;
    }

    //Clear BLKWRT bit
    FCTL1 = FWKEY;

    //Set LOCK bit
    FCTL3 = FWKEY + LOCK;
}

void FlashCtl_fillMemory32 (u32 value,u32 *flash_ptr,u16 count )
{
    //Clear Lock bit
    FCTL3 = FWKEY;

    //Enable long-word write
    FCTL1 = FWKEY + BLKWRT;

    //test busy
    while (count > 0)
    {
        while( (FCTL3) & BUSY) ;

        //Write to Flash
        *flash_ptr++ = value;

        count--;
    }

    //Clear BLKWRT bit
    FCTL1 = FWKEY;

    //Set LOCK bit
    FCTL3 = FWKEY + LOCK;
}

u8 FlashCtl_getStatus (u8 mask
    )
{
    return ((FCTL3 & mask ));
}

void FlashCtl_lockInfoA (void)
{
    //Disable global interrupts while doing RMW operation on LOCKA bit
    u16 gieStatus;
    gieStatus = __get_SR_register() & GIE;          //Store current SR register
    __disable_interrupt();                          //Disable global interrupt

    //Set the LOCKA bit in FCTL3.
    //Since LOCKA toggles when you write a 1 (and writing 0 has no effect),
    //read the register, XOR with LOCKA mask, mask the lower byte
    //and write it back.
    FCTL3 = FWKEY
        + ((FCTL3 ^ LOCKA) & 0xFF);

    //Reinstate SR register to restore global interrupt enable status
    __bis_SR_register(gieStatus);
}

void FlashCtl_unlockInfoA (void)
{
    //Disable global interrupts while doing RMW operation on LOCKA bit
    u16 gieStatus;
    gieStatus = __get_SR_register() & GIE;          //Store current SR register
    __disable_interrupt();                          //Disable global interrupt

    //Clear the LOCKA bit in FCTL3.
    //Since LOCKA toggles when you write a 1 (and writing 0 has no effect),
    //read the register, mask the lower byte, and write it back.
    FCTL3 = FWKEY
        + (FCTL3 & 0xFF);

    //Reinstate SR register to restore global interrupt enable status
    __bis_SR_register(gieStatus);
}



