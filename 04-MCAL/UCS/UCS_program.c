/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   17 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/


/*******************************Includes************************************/
/* LIB */
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

/*Include Own Driver header files */
#include "UCS_config.h"
#include "UCS_interface.h"
#include "UCS_private.h"


/***************************************************************************/
void UCS_voidInitClock(void)
{
    SetVCoreUp(3,3,3);                  // Increasing the VCORE to meet the requirements of 25MHz
    __bis_SR_register(SCG0);            // Disable the FLL control loop
    UCSCTL0 =0X0000;

    UCSCTL1 = UCS_DCO_DORSEL ;         //Selecting the range of clock

    UCSCTL2 = UCS_FLLD |               // ( [D] (  N  + 1 ) FLL_REFCLK ) FLL Loop Divider
              UCS_FLLN ;               // (  D  ( [N] + 1 ) FLL_REFCLK ) FLL Multiplier

    UCSCTL3 = UCS_FLL_DIVIDER |        // FLL Source divider
              UCS_FLL_SOURCE  ;        // Selecting the source of FLL

    UCSCTL4 = UCS_MCLK_SOURCE  |       // Selecting the source of MCLK
              UCS_ACLK_SOURCE  |       // Selecting the source of ACLK
              UCS_SMCLK_SOURCE ;       // Selecting the source of SMCLK

    UCSCTL5 = UCS_SMCLK_DIVIDER |      // Selecting the SMCLK Divider
              UCS_ACLK_DIVIDER  |      // Selecting the ACLK Divider
              UCS_MCLK_DVIDER   ;      // Selecting the MCLK Divider
    UCSCTL6 &= ~(XT1OFF   );            /*Enabling the external OSCat XIN and XOUT */
    UCSCTL6 |= XCAP_3;
    __bic_SR_register(SCG0);            // Enable the FLL control loop
    __delay_cycles(25000000);
    do
   {
        UCSCTL7 &= ~(XT2OFFG | XT1LFOFFG | DCOFFG);         // Clear XT2,XT1,DCO fault flags
        SFRIFG1 &= ~OFIFG;                                  // Clear fault flags

   } while (SFRIFG1 & OFIFG);                               // Test oscillator fault flag

    UCSCTL6 &= UCS_SMCLK_STATUS  ;                          // Enable SMCLK CLOCK

}


/* From Previous Drivers */

static void SetVCoreUp (u8  SVSH_level ,u8 SVMH_level , u8 VCORE_level )
{
    u8 i = (u8)1 ;
      // Open PMM registers for write access
      PMMCTL0_H = 0xA5;
      // disable svsl and svml
  //  // Make sure no flags are set for iterative sequences
  //  while ((PMMIFG & SVSMHDLYIFG) == 0);
  //  while ((PMMIFG & SVSMLDLYIFG) == 0);
  //  SVSMLCTL &= ~(SVSLE + SVMLE);

   for(i=0;i<= VCORE_level ; i++)
   {

       // Set SVS/SVM high side new level
       SVSMHCTL = SVSHE + SVSHRVL0 * i + SVMHE + SVSMHRRL0 * i;
       // Set SVM low side to new level
       SVSMLCTL = SVSLE + SVMLE + SVSMLRRL0 * i;
       // Wait till SVM is settled
       while ((PMMIFG & SVSMLDLYIFG) == 0);
       // Clear already set flags
       PMMIFG &= ~(SVMLVLRIFG + SVMLIFG);
       // Set VCore to new level
       PMMCTL0_L = PMMCOREV0 * i;
       // Wait till new level reached
       if ((PMMIFG & SVMLIFG))
           while ((PMMIFG & SVMLVLRIFG) == 0);
       // Set SVS/SVM low side to new level
       SVSMLCTL = SVSLE + SVSLRVL0 * i + SVMLE + SVSMLRRL0 * i;
       // Wait till SVM is settled
           while ((PMMIFG & SVSMLDLYIFG) == 0);

   }
   for(i = VCORE_level + 1  ;i <= SVSH_level ;i++ )
   {
//      // Make sure no flags are set for iterative sequences
//      while ((PMMIFG & SVSMHDLYIFG) == 0);
//      while ((PMMIFG & SVSMLDLYIFG) == 0);
       // Set SVS/SVM high side new level
       SVSMHCTL |= SVSHE + SVSHRVL0 * i;
       // Wait till SVM is settled
       while ((PMMIFG & SVSMHDLYIFG) == 0);
       // Clear already set flags
       PMMIFG &= ~(SVMHVLRIFG + SVMHIFG);

   }
   for(i = VCORE_level + 1  ;i <= SVMH_level ;i++ )
   {
//      // Make sure no flags are set for iterative sequences
//      while ((PMMIFG & SVSMHDLYIFG) == 0);
//      while ((PMMIFG & SVSMLDLYIFG) == 0);
       // Set SVS/SVM high side new level
       SVSMHCTL |= SVMHE + SVSMHRRL0 * i;
       // Wait till SVM is settled
       while ((PMMIFG & SVSMHDLYIFG) == 0);
       // Clear already set flags
       PMMIFG &= ~(SVMHVLRIFG + SVMHIFG);
       // Lock PMM registers for write access

   }
   PMMRIE |= SVSLPE + SVSHPE ;
   PMMCTL0_H = 0x00;
}




