/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   6 June 2022                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/*Libraries include*/
#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"


/*Own driver includes */
#include    "SPI_config.h"
#include    "SPI_interface.h"
#include    "SPI_private.h"
#include    <msp430.h>

void    SPI_voidInit(u8 Copy_u8Port)
{
    /*
     * Initialization Procedure:
     * set the UCSWRST bit
     * in UCBxCTL0 choose the clock polarity , phase ,MSB or LSB first, and the synchronous mode,Master or slave
     * in UCBxCTL1 reset the clock source then choose the clock source
     * in UCBxBR0 & UCBxBR1 choose the clock divider to BaudRate
     * BuadRate= F_clk / ( UCBxBR0 + ( UCBxBR1 * 256 ) )
     * then enable the SPI by clearing the UCSWRST
     *
     * */
    /* Sync-Mode  0:UART-Mode / 1:SPI-Mode */
    if( Copy_u8Port > SPI_A3)
        SPI_B_voidInit(Copy_u8Port);
    else
        SPI_A_voidInit(Copy_u8Port);


}
void    SPI_A_voidInit(u8 Copy_u8Port)
{
    switch(Copy_u8Port)
    {
        case SPI_A0:
             UCA0CTLW0 |= UCSWRST ;                          /* Enable Software reset as we can modify the SPI registers */

             UCA0CTLW0 &= ~0xFFFE ;                          /* Reseting all the register except reset bit */

             UCA0CTLW0 |= SPI_A0_CLOCK_PHASE    |            /* Choose the clock phase read then write or write then read */
                          SPI_A0_CLOCK_POLARITY |            /* Selecting the idle state of the clock high or low */
                          SPI_A0_FIRST_BIT      |            /* Select which bit is first sent MSB and LSB */
                          SPI_A0_DATA_BITS      |            /* Select the length of data is sent 7 bits or 8 bits */
                          SPI_A0_MODE           |            /* Select the mode of SPI Master or Slave */
                          UCSYNC                |            /* Select the synchronous Mode */
                          SPI_A0_CLOCK_SOURCE   ;            /* Select the clock source to SPI ACLK or SMCLK or Slave mode */

             UCA0BRW = SPI_A0_CLOCK_DIVIDER ;                /* divide the clock source by this value */
             UCA0CTLW0 &= ~UCSWRST ;
              break;

        case SPI_A1:
           UCA1CTLW0 |= UCSWRST ;                          /* Enable Software reset as we can modify the SPI registers */

           UCA1CTLW0 &= ~0xFFFE ;                          /* Reseting all the register except reset bit */

           UCA1CTLW0 |= SPI_A1_CLOCK_PHASE    |            /* Choose the clock phase read then write or write then read */
                        SPI_A1_CLOCK_POLARITY |            /* Selecting the idle state of the clock high or low */
                        SPI_A1_FIRST_BIT      |            /* Select which bit is first sent MSB and LSB */
                        SPI_A1_DATA_BITS      |            /* Select the length of data is sent 7 bits or 8 bits */
                        SPI_A1_MODE           |            /* Select the mode of SPI Master or Slave */
                        UCSYNC                |            /* Select the synchronous Mode */
                        SPI_A1_CLOCK_SOURCE   ;            /* Select the clock source to SPI ACLK or SMCLK or Slave mode */

           UCA1BRW = SPI_A1_CLOCK_DIVIDER ;                /* divide the clock source by this value */
           UCA1CTLW0 &= ~UCSWRST ;
            break;

        case SPI_A2:
            UCA2CTLW0 |= UCSWRST ;                          /* Enable Software reset as we can modify the SPI registers */

            UCA2CTLW0 &= ~0xFFFE ;                          /* Reseting all the register except reset bit */

            UCA2CTLW0 |= SPI_A2_CLOCK_PHASE    |            /* Choose the clock phase read then write or write then read */
                         SPI_A2_CLOCK_POLARITY |            /* Selecting the idle state of the clock high or low */
                         SPI_A2_FIRST_BIT      |            /* Select which bit is first sent MSB and LSB */
                         SPI_A2_DATA_BITS      |            /* Select the length of data is sent 7 bits or 8 bits */
                         SPI_A2_MODE           |            /* Select the mode of SPI Master or Slave */
                         UCSYNC                |            /* Select the synchronous Mode */
                         SPI_A2_CLOCK_SOURCE   ;            /* Select the clock source to SPI ACLK or SMCLK or Slave mode */

            UCA2BRW = SPI_A2_CLOCK_DIVIDER ;                /* divide the clock source by this value */
            UCA2CTLW0 &= ~UCSWRST ;
            break;

        case SPI_A3 :
            UCA3CTLW0 |= UCSWRST ;                          /* Enable Software reset as we can modify the SPI registers */

            UCA3CTLW0 &= ~0xFFFE ;                          /* Reseting all the register except reset bit */

            UCA3CTLW0 |= SPI_A3_CLOCK_PHASE    |            /* Choose the clock phase read then write or write then read */
                         SPI_A3_CLOCK_POLARITY |            /* Selecting the idle state of the clock high or low */
                         SPI_A3_FIRST_BIT      |            /* Select which bit is first sent MSB and LSB */
                         SPI_A3_DATA_BITS      |            /* Select the length of data is sent 7 bits or 8 bits */
                         SPI_A3_MODE           |            /* Select the mode of SPI Master or Slave */
                         UCSYNC                |            /* Select the synchronous Mode */
                         SPI_A3_CLOCK_SOURCE   ;            /* Select the clock source to SPI ACLK or SMCLK or Slave mode */

            UCA3BRW = SPI_A3_CLOCK_DIVIDER ;                /* divide the clock source by this value */
            UCA3CTLW0 &= ~UCSWRST ;
            break;

    }
}

void    SPI_A_voidSendDataSynch(u8 Copy_u8Port , u8 Copy_u8Data)
{
    switch(Copy_u8Port)
    {
        case SPI_A0:
            UCA0TXBUF = Copy_u8Data ;
            while( UCA0IFG & UCTXIFG == 0 ) ;
            break;

        case SPI_A1:
            UCA1TXBUF = Copy_u8Data ;
            while( UCA1IFG & UCTXIFG == 0 ) ;
            break;

        case SPI_A2:
            UCA2TXBUF = Copy_u8Data ;
            while( UCA2IFG & UCTXIFG == 0 ) ;
            break;

        case SPI_A3:
            UCA3TXBUF = Copy_u8Data ;
            while( UCA3IFG & UCTXIFG == 0 ) ;
            break;
    }
}

void    SPI_A_voidEnableInterrupt(u8 Copy_u8Port , u8 Copy_u8Interrupt)
{
    switch (Copy_u8Port)
    {
        case SPI_A0:
            UCA0IE |= Copy_u8Interrupt ;
            break;

        case SPI_A1:
            UCA1IE |= Copy_u8Interrupt ;
            break;

        case SPI_A2:
            UCA2IE |= Copy_u8Interrupt ;
            break;

        case SPI_A3:
            UCA3IE |= Copy_u8Interrupt ;
            break;
    }
}

void    SPI_A_voidDisableInterrupt(u8 Copy_u8Port , u8 Copy_u8Interrupt)
{
    switch (Copy_u8Port)
    {
        case SPI_A0:
            UCA0IE &= ~Copy_u8Interrupt ;
            break;

        case SPI_A1:
            UCA1IE &= ~Copy_u8Interrupt ;
            break;

        case SPI_A2:
            UCA2IE &= ~Copy_u8Interrupt ;
            break;

        case SPI_A3:
            UCA3IE &= ~Copy_u8Interrupt ;
            break;
    }
}

u8    SPI_A_u8GetInterruptStatus(u8 Copy_u8Port , u8 Copy_u8Interrupt )
{
    u8 Local_u8Return = 0 ;
    switch(Copy_u8Port)
    {
        case SPI_A0:
            if( UCA0IFG & Copy_u8Interrupt )
                Local_u8Return = 1 ;
            break ;

        case SPI_A1:
            if( UCA1IFG & Copy_u8Interrupt )
                Local_u8Return = 1 ;
            break ;

        case SPI_A2:
            if( UCA2IFG & Copy_u8Interrupt )
                Local_u8Return = 1 ;
            break ;

        case SPI_A3:
            if( UCA3IFG & Copy_u8Interrupt )
                Local_u8Return = 1 ;
            break ;
    }
    return Local_u8Return ;
}

 void SPI_B_voidInit(u8 Copy_u8Port)
{
    switch(Copy_u8Port)
    {
        case SPI_B0:

           UCB0CTLW0 |= UCSWRST ;                          /* Enable Software reset as we can modify the SPI registers */

           UCB0CTLW0 &= ~0xFFFE ;                          /* Reseting all the register except reset bit */

           UCB0CTLW0 |= SPI_B0_CLOCK_PHASE    |            /* Choose the clock phase read then write or write then read */
                        SPI_B0_CLOCK_POLARITY |            /* Selecting the idle state of the clock high or low */
                        SPI_B0_FIRST_BIT      |            /* Select which bit is first sent MSB and LSB */
                        SPI_B0_DATA_BITS      |            /* Select the length of data is sent 7 bits or 8 bits */
                        SPI_B0_MODE           |            /* Select the mode of SPI Master or Slave */
                        UCSYNC                |            /* Select the synchronous Mode */
                        SPI_B0_CLOCK_SOURCE   ;            /* Select the clock source to SPI ACLK or SMCLK or Slave mode */

           UCB0BRW = SPI_B0_CLOCK_DIVIDER ;                /* divide the clock source by this value */
           UCB0CTLW0 &= ~UCSWRST ;
           break;

        case SPI_B1:

            UCB1CTLW0 |= UCSWRST ;                          /* Enable Software reset as we can modify the SPI registers */

            UCB1CTLW0 &= ~0xFFFE ;                          /* Reseting all the register except reset bit */

            UCB1CTLW0 |= SPI_B1_CLOCK_PHASE    |            /* Choose the clock phase read then write or write then read */
                         SPI_B1_CLOCK_POLARITY |            /* Selecting the idle state of the clock high or low */
                         SPI_B1_FIRST_BIT      |            /* Select which bit is first sent MSB and LSB */
                         SPI_B1_DATA_BITS      |            /* Select the length of data is sent 7 bits or 8 bits */
                         SPI_B1_MODE           |            /* Select the mode of SPI Master or Slave */
                         UCSYNC                |            /* Select the synchronous Mode */
                         SPI_B1_CLOCK_SOURCE   ;            /* Select the clock source to SPI ACLK or SMCLK or Slave mode */

            UCB1BRW = SPI_B1_CLOCK_DIVIDER ;                /* divide the clock source by this value */
            UCB1CTLW0 &= ~UCSWRST;
            break;
    }
}
 void SPI_B_voidSendDataSynch(u8 Copy_u8Port,u8 Copy_u8Data)
 {
     switch(Copy_u8Port)
     {
         case SPI_B0:
             UCB0TXBUF = Copy_u8Data ;
             while( UCB0IFG & UCTXIFG == 0 ) ;
             break;

         case SPI_B1:
             UCB1TXBUF = Copy_u8Data ;
             while( UCB1IFG & UCTXIFG == 0 );
             break;
     }
 }
void SPI_B_voidEnableInterrupt(u8 Copy_u8Port,u8 Copy_u8Interrupt)
{
    switch (Copy_u8Port)
    {
        case SPI_B0:
            UCB0IE |= Copy_u8Interrupt ;
            break;

        case SPI_B1:
            UCB1IE |= Copy_u8Interrupt ;
            break;
    }
}
void SPI_B_voidDisableInterrupt(u8 Copy_u8Port,u8 Copy_u8Interrupt)
{
    switch (Copy_u8Port)
    {
        case SPI_B0:
            UCB0IE &= ~Copy_u8Interrupt ;
            break;

        case SPI_B1:
            UCB1IE &= ~Copy_u8Interrupt ;
            break;
    }
}
u8  SPI_B_u8GetInterruptStatus(u8 Copy_u8Port,u8 Copy_u8Interrupt)
{
    u8 Local_u8Return = 0 ;
    switch(Copy_u8Port)
    {
        case SPI_B0:
            if( UCB0IFG & Copy_u8Interrupt )
                Local_u8Return = 1 ;
            break ;

        case SPI_B1:
            if( UCB1IFG & Copy_u8Interrupt )
                Local_u8Return = 1 ;
            break ;
    }
    return Local_u8Return ;
}

//     SPI_A_Registers* Local_RegPTR = NULLPTR ;
//    switch (Copy_u8Port)
//    {
//        case SPI_A0 : Local_RegPTR = SPI_A0_REGISTERS ;  break;
//        case SPI_A1 : Local_RegPTR = SPI_A1_REGISTERS ;  break;
//        case SPI_A2 : Local_RegPTR = SPI_A2_REGISTERS ;  break;
//        case SPI_A3 : Local_RegPTR = SPI_A3_REGISTERS ;  break;
//    }
//    Local_RegPTR->UCAxCTLW0 |= UCSWRST ;  /* Enable Software Reset in order to change the configuration */
//    Local_RegPTR->UCAxCTLW0 &= ~0xFFFE ;  /* Reset the register */
//
//
//
//    Local_RegPTR->UCAxCTLW0 &= ~UCSWRST ; /* Disable software reset */
//
