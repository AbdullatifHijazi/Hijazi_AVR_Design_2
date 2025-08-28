/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   6 June 2022                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_SPI_SPI_PRIVATE_H_
#define _MCAL_SPI_SPI_PRIVATE_H_




#define     SPI_MASTER_MODE_SELECT              UCMST
#define     SPI_SLAVE_MODE_SELECT               0

#define     SPI_MSB_FIRST                       UCMSB
#define     SPI_LSB_FIRST                       0

#define     SPI_8_DATA_BIT                      0
#define     SPI_7_DATA_BIT                      UC7BIT

#define     SPI_READ_WRITE                      UCCKPH
#define     SPI_WRITE_READ                      0

#define     SPI_LOW_POLARITY                    0
#define     SPI_HIGH_POLARITY                   UCCKPL

#define     SPI_CLOCK_SOURCE_SLAVE_MODE         UCSSEL__UCLK
#define     SPI_CLOCK_SOURCE_ACLK               UCSSEL__ACLK
#define     SPI_CLOCK_SOURCE_SMCLK              UCSSEL__SMCLK




typedef struct
{
    u16 UCAxCTLW0       ; /*00h*/
    u16 Data_Fill_0[2]  ; /*02h ~ 04h*/
    u16 UCAxBRW         ; /*06h*/
    u16 Data_Fill_1     ; /*08h*/
    u16 UCAxSTATW       ; /*0Ah*/
    u16 UCAxRXBUF       ; /*0Ch*/
    u16 UCAxTXBUF       ; /*0Eh*/
    u16 Data_Fill_2[5]  ; /*10h 12h 14h 16h 18h */
    u16 UCAxIE          ; /*1Ah*/
    u16 UCAxIFG         ; /*1Ch*/

}SPI_A_Registers ;

typedef struct
{
    u16 UCBxCTLW0       ; /*00h*/
    u16 Data_Fill_0[2]  ; /*02h 04h*/
    u16 UCBxBRW         ; /*06h*/
    u16 UCBxSTATW       ; /*08h*/
    u16 Data_Fill_1     ; /*0Ah*/
    u16 UCBxRXBUF       ; /*0Ch*/
    u16 UCBxTXBUF       ; /*0Eh*/
    u16 Data_Fill_2[12] ; /*10h ~1Eh [8]  20h ~28h[4] */
    u16 UCBxIE          ; /*2Ah */
    u16 UCBxIFG         ; /*2Eh */
}SPI_B_Registers;

#define     SPI_A0_BASE_ADDRESS             0x05C0
#define     SPI_A1_BASE_ADDRESS             0x05E0
#define     SPI_A2_BASE_ADDRESS             0x0600
#define     SPI_A3_BASE_ADDRESS             0x0620

#define     SPI_B0_BASE_ADDRESS             0x0640
#define     SPI_B1_BASE_ADDRESS             0x0680


#define     SPI_A0_REGISTERS                ((SPI_A_Registers*)(SPI_A0_BASE_ADDRESS))
#define     SPI_A1_REGISTERS                ((SPI_A_Registers*)(SPI_A1_BASE_ADDRESS))
#define     SPI_A2_REGISTERS                ((SPI_A_Registers*)(SPI_A2_BASE_ADDRESS))
#define     SPI_A3_REGISTERS                ((SPI_A_Registers*)(SPI_A3_BASE_ADDRESS))

#endif /* 04_MCAL_SPI_SPI_PRIVATE_H_ */
