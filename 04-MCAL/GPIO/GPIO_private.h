/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   21 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef MCAL_DIO_DIO_PRIVATE_H_
#define MCAL_DIO_DIO_PRIVATE_H_

/***************************************************************************/
/*                         Port Base Addresses                             */
/***************************************************************************/
#define PORT01_BASE                 (0x0200)
#define PORT02_BASE                 (0x0201)
#define PORT03_BASE                 (0x0220)
#define PORT04_BASE                 (0x0221)
#define PORT05_BASE                 (0x0240)
#define PORT06_BASE                 (0x0241)
#define PORT07_BASE                 (0x0260)
#define PORT08_BASE                 (0x0261)
#define PORT09_BASE                 (0x0280)
#define PORT10_BASE                 (0x0281)
#define PORT11_BASE                 (0x02A0)
#define PORT12_BASE                 (0x0320)


#define GPIO_PORT_BASE(GPIO_PORT)        (GPIO_TypeDef*)(PORT01_BASE + ( (GPIO_PORT / 2) * 0X0020) +( (GPIO_PORT % 2) * 0X001))
#define GPIO_NO_PINS                86
/***************************************************************************/


/***************************************************************************/
/*                           GPIO Register struct                          */
/***************************************************************************/

typedef struct GPIO_struct
{
  volatile u8 PIN;
  volatile u8 data_1;
  volatile u8 POUT;
  volatile u8 data_2;
  volatile u8 PDIR;
  volatile u8 data_3;
  volatile u8 PREN;
  volatile u8 data_4;
  volatile u8 PDS;
  volatile u8 data_5;
  volatile u8 PSEL0;
  volatile u8 data_6[13];
  volatile u8 PIES;
  volatile u8 data_7;
  volatile u8 PIE;
  volatile u8 data_8;
  volatile u8 PIFG;
} GPIO_TypeDef;
/***************************************************************************/

/***************************************************************************/
/**/
/***************************************************************************/


#define PORT01                      ((GPIO_TypeDef *)PORT01_BASE)
#define PORT02                      ((GPIO_TypeDef *)PORT02_BASE)
#define PORT03                      ((GPIO_TypeDef *)PORT03_BASE)
#define PORT04                      ((GPIO_TypeDef *)PORT04_BASE)
#define PORT05                      ((GPIO_TypeDef *)PORT05_BASE)
#define PORT06                      ((GPIO_TypeDef *)PORT06_BASE)
#define PORT07                      ((GPIO_TypeDef *)PORT07_BASE)
#define PORT08                      ((GPIO_TypeDef *)PORT08_BASE)
#define PORT09                      ((GPIO_TypeDef *)PORT09_BASE)
#define PORT10                      ((GPIO_TypeDef *)PORT10_BASE)
#define PORT11                      ((GPIO_TypeDef *)PORT11_BASE)






static void (*GPIO_INTERRUPT_PTR[2][8])(void) = {NULLPTR};



#endif /* MCAL_DIO_DIO_PRIVATE_H_ */
