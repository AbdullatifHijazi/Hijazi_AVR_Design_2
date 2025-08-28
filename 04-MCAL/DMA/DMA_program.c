/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   14 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#include "../../00-LIB/BIT_MATH/BIT_MATH.h"
#include "../../00-LIB/STD_TYPES/STD_TYPES.h"
#include "../../00-LIB/Uitles/UTILES.h"

#include "DMA_config.h"
#include "DMA_interface.h"
#include "DMA_private.h"
#include <msp430.h>
#include <msp430f5xx_6xxgeneric.h>


void DMA_voidInitAllChannels(void)
{

    DMACTL0 = DMA_CH0_TRIGGER_SOURCE | (DMA_CH1_TRIGGER_SOURCE<<8);
    DMACTL1 = DMA_CH2_TRIGGER_SOURCE;                          /* Selecting the trigger source for all channels */


    DMA0CTL = DMA_CH0_TRIGGER_TYPE   |
              DMA_CH0_TRANSFER_MODE  |
              DMA_CH0_TRANSFER_UNIT  ;

    DMA1CTL = DMA_CH1_TRIGGER_TYPE   |
              DMA_CH1_TRANSFER_MODE  |
              DMA_CH1_TRANSFER_UNIT  ;

    DMA2CTL = DMA_CH2_TRIGGER_TYPE   |
              DMA_CH2_TRANSFER_MODE  |
              DMA_CH2_TRANSFER_UNIT  ;


    DMA0SZ  = DMA_CH0_TRANSFER_SIZE  ;                       /* assign the number of word or bytes will be transfered */
    DMA1SZ  = DMA_CH1_TRANSFER_SIZE  ;
    DMA2SZ  = DMA_CH2_TRANSFER_SIZE  ;

}


void DMA_voidChannelInit(DMA_initParam *param)
{
    u8 triggerOffset = (param->channelSelect >> 4);

    //Reset and Set DMA Control 0 Register
    HWREG16(DMA_BASE + param->channelSelect + OFS_DMA0CTL) =
        param->transferModeSelect //Set Transfer Mode
        + param->transferUnitSelect //Set Transfer Unit Size
        + param->triggerTypeSelect; //Set Trigger Type

    //Set Transfer Size Amount
    HWREG16(DMA_BASE + param->channelSelect + OFS_DMA0SZ) = param->transferSize;

    if (triggerOffset & 0x01){   //Odd Channel
        HWREG16(DMA_BASE + (triggerOffset & 0x0E)) &= 0x00FF; //Reset Trigger Select
        HWREG16(DMA_BASE +
            (triggerOffset & 0x0E)) |= (param->triggerSourceSelect << 8);
    } else   { //Even Channel
        HWREG16(DMA_BASE + (triggerOffset & 0x0E)) &= 0xFF00; //Reset Trigger Select
        HWREG16(DMA_BASE + (triggerOffset & 0x0E)) |= param->triggerSourceSelect;
    }
}


void DMA_voidSetSrcAddress(u8 channelSelect,u32 srcAddress,u16 directionSelect)
{
    //Set the Source Address
    __data16_write_addr((unsigned short)(DMA_BASE + channelSelect + OFS_DMA0SA),
        srcAddress);

    //Reset bits before setting them
    HWREG16(DMA_BASE + channelSelect + OFS_DMA0CTL) &= ~(DMASRCINCR_3);
    HWREG16(DMA_BASE + channelSelect + OFS_DMA0CTL) |= directionSelect;
}

//#pragma CODE_SECTION(DMA_voidSetDstAddress,".Run_From_Ram")
void DMA_voidSetDstAddress(u8 channelSelect,u32 dstAddress,u16 directionSelect)
{
    //Set the Destination Address
    __data16_write_addr((unsigned short)(DMA_BASE + channelSelect + OFS_DMA0DA),
        dstAddress);

    //Reset bits before setting them
    HWREG16(DMA_BASE + channelSelect + OFS_DMA0CTL) &= ~(DMADSTINCR_3);
    HWREG16(DMA_BASE + channelSelect + OFS_DMA0CTL) |= (directionSelect << 2);
}
//#pragma CODE_SECTION(DMA_voidSetDstAddress_,".Run_From_Ram")
void DMA_voidSetDstAddress_(u8 channelSelect,u32 dstAddress)
{
    //Set the Destination Address
    __data16_write_addr((unsigned short)(DMA_BASE + channelSelect + OFS_DMA0DA),
        dstAddress);

//    //Reset bits before setting them
//    HWREG16(DMA_BASE + channelSelect + OFS_DMA0CTL) &= ~(DMADSTINCR_3);
//    HWREG16(DMA_BASE + channelSelect + OFS_DMA0CTL) |= (directionSelect << 2);
}
//#pragma CODE_SECTION(DMA_voidEnableTransfers,".Run_From_Ram")
void DMA_voidEnableTransfers(u8 channelSelect)
{
    HWREG16(DMA_BASE + channelSelect + OFS_DMA0CTL) |= DMAEN;
}


void DMA_voidDisableTransfers(u8 channelSelect)
{
    HWREG16(DMA_BASE + channelSelect + OFS_DMA0CTL) &= ~(DMAEN);
}


void DMA_voidEnableInterrupt(u8 channelSelect)
{
    HWREG16(DMA_BASE + channelSelect + OFS_DMA0CTL) |= DMAIE;
}


void DMA_voidDisableInterrupt(u8 channelSelect)
{
    HWREG16(DMA_BASE + channelSelect + OFS_DMA0CTL) &= ~DMAIE;

}


/************************************** Interrupt Section ***************************************/

void DMA_voidSetCallBack(u8 Copy_u8Channel , void (*Copy_FPtr)(void))
{
    switch (Copy_u8Channel)
    {
        case DMA_CHANNEL_0:
            DMA_INTERRUPT_PTR[0] = Copy_FPtr;
            break;
        case DMA_CHANNEL_1:
            DMA_INTERRUPT_PTR[1] = Copy_FPtr;
            break;
        case DMA_CHANNEL_2:
            DMA_INTERRUPT_PTR[2] = Copy_FPtr;
            break;
    }
}

ISR(DMA_VECTOR,DMA_Handler)
{
    switch(__even_in_range(DMAIV,DMAIV_DMA2IFG))
    {
        case DMAIV_NONE:
            break;

        case DMAIV_DMA0IFG:
            DMA_INTERRUPT_PTR[0]();
            DMA0CTL&= ~DMAIFG ;
            break;

        case DMAIV_DMA1IFG:
            DMA_INTERRUPT_PTR[1]();
            DMA1CTL &= ~DMAIFG;
            break;

        case DMAIV_DMA2IFG:
            DMA_INTERRUPT_PTR[2]();
            DMA2CTL &= ~DMAIFG;
            break;
    }
}
