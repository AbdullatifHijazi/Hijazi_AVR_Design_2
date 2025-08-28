
/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   14 April 2022                                             */
/*  Version  :   V0.1                                                      */
/***************************************************************************/



#ifndef MCAL_01_UCS_UCS_PRIVATE_H_
#define MCAL_01_UCS_UCS_PRIVATE_H_



/*
 * Available clock signals :
 *
 * ACLK :   Auxiliary clock
 * MCLK :   Master Clock
 * SMCLK:   Subsystem master clock
 *
 * Available clock sources :
 * XT1CLK   :   external Oscillator 1
 * VLOCLK   :   internal very low power-frequency oscillator [10kHz]
 * REFOCLK  :   internal trimmed low frequency oscillator    [32kHz]
 * DCOCLK   :   internal Digitally controlled oscillator
 * DCOCLKDIV:   DCO divided by divider
 * XT2CLK   :   external Oscillator 2
 * */
/*MCLK*/
                    /*SOURCE*/
#define     UCS_MCLK_SOURCE_XT1CLK      SELM__XT1CLK
#define     UCS_MCLK_SOURCE_VLOCLK      SELM__VLOCLK
#define     UCS_MCLK_SOURCE_REFOCLK     SELM__REFOCLK
#define     UCS_MCLK_SOURCE_DCOCLK      SELM__DCOCLK
#define     UCS_MCLK_SOURCE_DCOCLKDIV   SELM__DCOCLKDIV
#define     UCS_MCLK_SOURCE_XT2CLK      SELM__XT2CLK
                    /*DIVIDER*/
#define     UCS_MCLK_DIVIDER_1          DIVM__1
#define     UCS_MCLK_DIVIDER_2          DIVM__2
#define     UCS_MCLK_DIVIDER_4          DIVM__4
#define     UCS_MCLK_DIVIDER_8          DIVM__8
#define     UCS_MCLK_DIVIDER_16         DIVM__16
#define     UCS_MCLK_DIVIDER_32         DIVM__32

                    /*DCO RANGES*/
#define     UCS_DCO_RANGE_0             DCORSEL_0
#define     UCS_DCO_RANGE_1             DCORSEL_1
#define     UCS_DCO_RANGE_2             DCORSEL_2
#define     UCS_DCO_RANGE_3             DCORSEL_3
#define     UCS_DCO_RANGE_4             DCORSEL_4
#define     UCS_DCO_RANGE_5             DCORSEL_5
#define     UCS_DCO_RANGE_6             DCORSEL_6
#define     UCS_DCO_RANGE_7             DCORSEL_7
                    /*FLL*/
/*FLLD*/
#define     UCS_FLLD_1                  FLLD__1
#define     UCS_FLLD_2                  FLLD__2
#define     UCS_FLLD_4                  FLLD__4
#define     UCS_FLLD_8                  FLLD__8
#define     UCS_FLLD_16                 FLLD__16
#define     UCS_FLLD_32                 FLLD__32

/*FLL SOURCE*/

#define     UCS_FLL_SOURCE_XT1CLK       SELREF__XT1CLK
#define     UCS_FLL_SOURCE_REFOCLK      SELREF__REFOCLK
#define     UCS_FLL_SOURCE_XT2CLK       SELREF__XT2CLK

/*FLL DIVIDER*/

#define     UCS_FLL_DIVIDER_1           FLLREFDIV__1
#define     UCS_FLL_DIVIDER_2           FLLREFDIV__2
#define     UCS_FLL_DIVIDER_4           FLLREFDIV__4
#define     UCS_FLL_DIVIDER_8           FLLREFDIV__8
#define     UCS_FLL_DIVIDER_16          FLLREFDIV__16
/***************************************************************************/

/*ACLK*/
                    /*SOURCE*/
#define     UCS_ACLK_SOURCE_XT1CLK      SELA__XT1CLK
#define     UCS_ACLK_SOURCE_VLOCLK      SELA__VLOCLK
#define     UCS_ACLK_SOURCE_REFOCLK     SELA__REFOCLK
#define     UCS_ACLK_SOURCE_DCOCLK      SELA__DCOCLK
#define     UCS_ACLK_SOURCE_DCOCLKDIV   SELA__DCOCLKDIV
#define     UCS_ACLK_SOURCE_XT2CLK      SELA__XT2CLK

                    /*DIVIDER*/
#define     UCS_ACLK_DIVIDER_1          DIVA__1
#define     UCS_ACLK_DIVIDER_2          DIVA__2
#define     UCS_ACLK_DIVIDER_4          DIVA__4
#define     UCS_ACLK_DIVIDER_8          DIVA__8
#define     UCS_ACLK_DIVIDER_16         DIVA__16
#define     UCS_ACLK_DIVIDER_32         DIVA__32

/***************************************************************************/

/*SMCLK*/
                    /*SOURCES*/
#define     UCS_SMCLK_SOURCE_XT1CLK      SELS__XT1CLK
#define     UCS_SMCLK_SOURCE_VLOCLK      SELS__VLOCLK
#define     UCS_SMCLK_SOURCE_REFOCLK     SELS__REFOCLK
#define     UCS_SMCLK_SOURCE_DCOCLK      SELS__DCOCLK
#define     UCS_SMCLK_SOURCE_DCOCLKDIV   SELS__DCOCLKDIV
#define     UCS_SMCLK_SOURCE_XT2CLK      SELS__XT2CLK

                    /*DIVIDER*/
#define     UCS_SMCLK_DIVIDER_1          DIVS__1
#define     UCS_SMCLK_DIVIDER_2          DIVS__2
#define     UCS_SMCLK_DIVIDER_4          DIVS__4
#define     UCS_SMCLK_DIVIDER_8          DIVS__8
#define     UCS_SMCLK_DIVIDER_16         DIVS__16
#define     UCS_SMCLK_DIVIDER_32         DIVS__32

#define     UCS_SMCLK_ENABLE             SMCLKOFF
#define     UCS_SMCLK_DISABLE           ~SMCLKOFF
/***************************************************************************/
static void SetVCoreUp (u8  SVSH_level ,u8 SVMH_level , u8 VCORE_level );


#endif /* 01_MCAL_01_UCS_UCS_PRIVATE_H_ */
