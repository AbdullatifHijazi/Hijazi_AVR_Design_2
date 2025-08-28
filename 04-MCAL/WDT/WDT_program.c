/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   21 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include <WDT_interface.h>
#include "msp430.h"

void WDT_voidDisableWatchDogTimer(void)
{
    WDTCTL = WDTPW | WDTHOLD;   // stop watchdog timer
}
void WDT_voidEnableWatchDogTimer(void)
{

}

void WDT_voidGenerateWatchdogReset(void)
{
    WDTCTL = 0 ;
    while(1);
}
