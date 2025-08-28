/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   14 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_DMA_DMA_CONFIG_H_
#define _MCAL_DMA_DMA_CONFIG_H_
/*
 * OPTIONS:
 *
 *
 *
 * */


/***************************************************************************/
/*              DMA Channel [0] Configuration                              */
/***************************************************************************/

#define     DMA_CH0_TRIGGER_SOURCE          DMA_TRIGGERSOURCE_13
#define     DMA_CH0_TRANSFER_MODE           DMA_TRANSFER_BLOCK
#define     DMA_CH0_TRANSFER_SIZE           14
#define     DMA_CH0_TRANSFER_UNIT           DMA_SIZE_SRCWORD_DSTWORD
#define     DMA_CH0_TRIGGER_TYPE            DMA_TRIGGER_RISINGEDGE

/***************************************************************************/


/***************************************************************************/
/*              DMA Channel [1] Configuration                              */
/***************************************************************************/

#define     DMA_CH1_TRIGGER_SOURCE          DMA_TRIGGERSOURCE_24
#define     DMA_CH1_TRANSFER_MODE           DMA_TRANSFER_REPEATED_SINGLE
#define     DMA_CH1_TRANSFER_SIZE           1
#define     DMA_CH1_TRANSFER_UNIT           DMA_SIZE_SRCWORD_DSTWORD
#define     DMA_CH1_TRIGGER_TYPE            DMA_TRIGGER_RISINGEDGE

/***************************************************************************/


/***************************************************************************/
/*              DMA Channel [2] Configuration                              */
/***************************************************************************/

#define     DMA_CH2_TRIGGER_SOURCE          DMA_TRIGGERSOURCE_16
#define     DMA_CH2_TRANSFER_MODE           DMA_TRANSFER_REPEATED_SINGLE
#define     DMA_CH2_TRANSFER_SIZE           1
#define     DMA_CH2_TRANSFER_UNIT           DMA_SIZE_SRCWORD_DSTWORD
#define     DMA_CH2_TRIGGER_TYPE            DMA_TRIGGER_RISINGEDGE

/***************************************************************************/


/***************************************************************************/
/*              DMA Channel [3] Configuration                              */
/***************************************************************************/

#define     DMA_CH3_TRIGGER_SOURCE
#define     DMA_CH3_TRANSFER_MODE
#define     DMA_CH3_TRANSFER_SIZE
#define     DMA_CH3_TRANSFER_UNIT
#define     DMA_CH3_TRIGGER_TYPE

/***************************************************************************/






#endif /* 04_MCAL_DMA_DMA_CONFIG_H_ */
