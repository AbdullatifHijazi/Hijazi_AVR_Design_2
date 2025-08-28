
/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   14 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef MCAL_01_UCS_UCS_CONFIG_H_
#define MCAL_01_UCS_UCS_CONFIG_H_



/*=========================================================================*/
/*                  Configuration of Master Clock MCLK                     */
/*=========================================================================*/

/*[1] Select the source of MCLK*/
/**
 * Options :
 *
        UCS_MCLK_SOURCE_XT1CLK      --> External Oscillator 1
        UCS_MCLK_SOURCE_VLOCLK      --> Very low power very low frequency [10 kHz]
        UCS_MCLK_SOURCE_REFOCLK     --> Internal Trimmed Low-Frequency Reference Oscillator [32.768 kHz]
        UCS_MCLK_SOURCE_DCOCLK      --> internal digitally controlled Oscillator    F_DCO = D(N+1)(FLL_REFCLK)
        UCS_MCLK_SOURCE_DCOCLKDIV   --> DCO divided by the divider
        UCS_MCLK_SOURCE_XT2CLK      --> External Oscillator 2
 */
#define     UCS_MCLK_SOURCE     UCS_MCLK_SOURCE_DCOCLK



/* [2] Select the divider of the MCLK Source
 * Options:
 *          UCS_MCLK_DIVIDER_1
 *          UCS_MCLK_DIVIDER_2
 *          UCS_MCLK_DIVIDER_4
 *          UCS_MCLK_DIVIDER_8
 *          UCS_MCLK_DIVIDER_16
 *          UCS_MCLK_DIVIDER_32
 *
 * */
#define     UCS_MCLK_DVIDER     UCS_MCLK_DIVIDER_1

/*
 * [3] Enable SMCLK
 * Options :
 *          UCS_MCLK_ENABLE
 *          UCS_MCLK_DISABLE
 */



/* DCO */
/*
 * steps range from 0 ~ 31
 * */
#define     UCS_DCO         0
/* MOD */
/*
 * steps range from 0 ~ 31
 * */
#define     UCS_MOD         0

/*Ranges for DCO*/
/**
 * UCS_DCO_RANGE_0
 * UCS_DCO_RANGE_1
 * UCS_DCO_RANGE_2
 * UCS_DCO_RANGE_3
 * UCS_DCO_RANGE_4
 * UCS_DCO_RANGE_5
 * UCS_DCO_RANGE_6
 * UCS_DCO_RANGE_7
 *
 */
#define     UCS_DCO_DORSEL      UCS_DCO_RANGE_5

/* FLLD */
/*options:
 *
 * UCS_FLLD_1
 * UCS_FLLD_2
 * UCS_FLLD_4
 * UCS_FLLD_8
 * UCS_FLLD_16
 * UCS_FLLD_32
 *
 * */
#define     UCS_FLLD        UCS_FLLD_2
/* FLLN*/
/**
 * F_DCO = D ( N+1) F_FLLREFCLK
 * 25 MHz --> 1*(768+1) * 32768 = 25MHz
 * Options :
 * 0 ~ 1023
 * 1  MHz  --->                  N=30
 * 8  MHz  --->                  N=243
 * 16 MHz  --->                  N=487
 * 20 MHz  --->                  N=609
 * 25 MHz  --->                  N=762
 */
#define     UCS_FLLN             380//762

/*FLL_SOURCE_DIVIDER*/
/**
 * UCS_FLL_DIVIDER_1
 * UCS_FLL_DIVIDER_2
 * UCS_FLL_DIVIDER_4
 * UCS_FLL_DIVIDER_8
 * UCS_FLL_DIVIDER_16
 */
#define     UCS_FLL_DIVIDER     UCS_FLL_DIVIDER_1

/*FLL Reference source*/
/**
 * Options:
 * UCS_FLL_SOURCE_XT1CLK
 * UCS_FLL_SOURCE_REFOCLK
 * UCS_FLL_SOURCE_XT2CLK
 */

#define     UCS_FLL_SOURCE      UCS_FLL_SOURCE_REFOCLK


/***************************************************************************/


/*=========================================================================*/
/*                      Configuration of Auxiliary Clock                   */
/*=========================================================================*/

/*
 * Options :
 *
 * UCS_ACLK_SOURCE_XT1CLK
 * UCS_ACLK_SOURCE_VLOCLK
 * UCS_ACLK_SOURCE_REFOCLK
 * UCS_ACLK_SOURCE_DCOCLK
 * UCS_ACLK_SOURCE_DCOCLKDIV
 * UCS_ACLK_SOURCE_XT2CLK
 *
 * */
#define     UCS_ACLK_SOURCE     UCS_ACLK_SOURCE_REFOCLK

#define     UCS_ACLK_DIVIDER    UCS_ACLK_DIVIDER_1

/***************************************************************************/

/*=========================================================================*/
/*                      Configuration of Subsystem Master Clock            */
/*=========================================================================*/

/* SMCLK SOURCE
 * Options :
 *
 * UCS_SMCLK_SOURCE_XT1CLK
 * UCS_SMCLK_SOURCE_VLOCLK
 * UCS_SMCLK_SOURCE_REFOCLK
 * UCS_SMCLK_SOURCE_DCOCLK
 * UCS_SMCLK_SOURCE_DCOCLKDIV
 * UCS_SMCLK_SOURCE_XT2CLK
 *
 * */
#define     UCS_SMCLK_SOURCE    UCS_SMCLK_SOURCE_DCOCLK
#define     UCS_SMCLK_STATUS    UCS_SMCLK_ENABLE



#define     UCS_SMCLK_DIVIDER   UCS_SMCLK_DIVIDER_1

#endif /* 01_MCAL_01_UCS_UCS_CONFIG_H_ */
