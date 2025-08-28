/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   6 June 2022                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_SPI_SPI_INTERFACE_H_
#define _MCAL_SPI_SPI_INTERFACE_H_








#define         SPI_A0                      0
#define         SPI_A1                      1
#define         SPI_A2                      2
#define         SPI_A3                      3

#define         SPI_B0                      4
#define         SPI_B1                      5

#define         SPI_TRANSIMIT_INTERRUPT     BIT1
#define         SPI_RECEIVE_INTERRUPT       BIT0



void    SPI_voidInit(u8 Copy_u8Port);



void    SPI_A_voidInit(u8 Copy_u8Port);

void    SPI_A_voidSendDataSynch(u8 Copy_u8Port , u8 Copy_u8Data);

void    SPI_A_voidEnableInterrupt(u8 Copy_u8Port , u8 Copy_u8Interrupt) ;

void    SPI_A_voidDisableInterrupt(u8 Copy_u8Port , u8 Copy_u8Interrupt) ;

u8      SPI_A_u8GetInterruptStatus(u8 Copy_u8Port , u8 Copy_u8Interrupt );



void    SPI_B_voidInit(u8 Copy_u8Port);

void    SPI_B_voidSendDataSynch(u8 Copy_u8Port,u8 Copy_u8Data)   ;

void    SPI_B_voidEnableInterrupt(u8 Copy_u8Port,u8 Copy_u8Interrupt)   ;

void    SPI_B_voidDisableInterrupt(u8 Copy_u8Port,u8 Copy_u8Interrupt)  ;

u8      SPI_B_u8GetInterruptStatus(u8 Copy_u8Port,u8 Copy_u8Interrupt);


#endif /* 04_MCAL_SPI_SPI_INTERFACE_H_ */
