/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   26 Jan 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/* Include Libraries*/
#include <04-MCAL/ADC10/ADC10_interface.h>
#include <03-HAL/02-LCD/LCD_interface.h>
#include <03-HAL/04-Relays/RELAY_config.h>
#include <03-HAL/04-Relays/RELAY_interface.h>
#include <03-HAL/04-Relays/RELAY_private.h>
#include <03-HAL/06-Switches/Switches_interface.h>
#include <../../04-MCAL/GPIO/GPIO_interface.h>
#include <STD_TYPES.h>
#include <msp430.h>
#include <UTILES.h>
#include <intrinsics.h>








void RELAY_voidSetStatus(u8 Copy_u8Relay , u8 Copy_u8Status)
{
    switch(Copy_u8Relay)
    {
        case RELAY_PHASE_A:
            GPIO_voidSetPinValue(RELAY_PHASE_A_PORT_PIN ,Copy_u8Status);    break;
        case RELAY_PHASE_B:
            GPIO_voidSetPinValue(RELAY_PHASE_B_PORT_PIN ,Copy_u8Status);    break;
        case RELAY_PHASE_C:
            GPIO_voidSetPinValue(RELAY_PHASE_C_PORT_PIN ,Copy_u8Status);    break;
        case RELAY_1:
            GPIO_voidSetPinValue(RELAY_1_PORT_PIN ,Copy_u8Status);          break;
        case RELAY_2:
            GPIO_voidSetPinValue(RELAY_2_PORT_PIN ,Copy_u8Status);          break;
        case RELAY_3:
            GPIO_voidSetPinValue(RELAY_3_PORT_PIN ,Copy_u8Status);          break;
        case RELAY_4:
            GPIO_voidSetPinValue(RELAY_4_PORT_PIN ,Copy_u8Status);          break;

    }
}

__inline void RELAY_1_OPEN(void)
{GPIO_voidClearPin(RELAY_1_PORT_PIN);}

__inline void RELAY_2_OPEN(void)
{GPIO_voidClearPin(RELAY_2_PORT_PIN);}

__inline void RELAY_3_OPEN(void)
{GPIO_voidClearPin(RELAY_3_PORT_PIN);}

__inline void RELAY_4_OPEN(void)
{GPIO_voidClearPin(RELAY_4_PORT_PIN);}

__inline void RELAY_1_CLOSE(void)
{GPIO_voidSetPin(RELAY_1_PORT_PIN);}

__inline void RELAY_2_CLOSE(void)
{GPIO_voidSetPin(RELAY_2_PORT_PIN);}

__inline void RELAY_3_CLOSE(void)
{GPIO_voidSetPin(RELAY_3_PORT_PIN);}

__inline void RELAY_4_CLOSE(void)
{GPIO_voidSetPin(RELAY_4_PORT_PIN);}




__inline void RELAY_PHASE_A_OPEN(void)
{GPIO_voidClearPin(RELAY_PHASE_A_PORT_PIN);}

__inline void RELAY_PHASE_B_OPEN(void)
{GPIO_voidClearPin(RELAY_PHASE_B_PORT_PIN);}

__inline void RELAY_PHASE_C_OPEN(void)
{GPIO_voidClearPin(RELAY_PHASE_C_PORT_PIN);}

__inline void RELAY_PHASE_A_CLOSE(void)
{GPIO_voidSetPin(RELAY_PHASE_A_PORT_PIN);}

__inline void RELAY_PHASE_B_CLOSE(void)
{GPIO_voidSetPin(RELAY_PHASE_B_PORT_PIN);}

__inline void RELAY_PHASE_C_CLOSE(void)
{GPIO_voidSetPin(RELAY_PHASE_C_PORT_PIN);}





