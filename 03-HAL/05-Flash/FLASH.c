/**
 * This file was run with Python script version 1.0.0
 * @file    FLASH.c
 * @author  Mohamed Hamed elsaidy
 * @version V1.0.0
 * @date    21/3/2016
 * @brief
 * @copyright
*
* THIS CODE IS PROPERTY OF ELSEWEDY ELECTROMETER COMPANY AND ITS LICENSEES. COPYING
* USING, OR MODIFYING THIS CODE BY ANY OTHER PARTY IS PROHIBITED.
* THIS CODE AND INFORMATION ARE PROVIDED AS IT IS WITHOUT WARRANTY OF ANY
* KIND, EITHER EXPRESSED OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
* IMPLIED WARRANTIES OF MERCHANTABILITY AND/OR FITNESS FOR A
* PARTICULAR PURPOSE.
*
* <h2><center>&copy; COPYRIGHT 2015 www.sewedy.com.eg</center></h2>
*
* <b>References</b>

* - Ref_Documents folder .
*
* <b>Edit History For File</b>

*  This section contains comments describing changes made to this file.

*  Notice that changes are listed in reverse chronological order.

* <table border>
* <tr>
*   <td><b> when </b></td>
*   <td><b> who </b></td>
*   <td><b> what, where, why </b></td>
* </tr>
* <tr>
*   <td> 21/3/2016 </td>
*   <td> Mohamed Hamed elsaidy </td>
*   <td>  Create the file</td>
* </tr>
* </table>

*/
/** @addtogroup HAL
 *@{
 */
/** @addtogroup FLASH
 *@{
 */
/*============================================================================================
 *         Include Files
 * ===========================================================================================*/
//#include "config.h"
#include <STD_TYPES.h>
#include "FLASH.h"
#include "../../04-MCAL/SPI/SPI_interface.h"
#include "../../04-MCAL/GPIO/GPIO_interface.h"
//#include "LowLevelInit.h"
#include "io.h"
#include "rtc_c.h"
#include "TOL_Serial.h"


#define FLASH_CS_LOW                _delay_cycles(1);GPIO_gClrPin(CONFIG_FLASH_CS_PORT, CONFIG_FLASH_CS_PIN);delay_cycles(1)
#define FLASH_CS_HIGH               _delay_cycles(1);GPIO_gSetPin(CONFIG_FLASH_CS_PORT, CONFIG_FLASH_CS_PIN);delay_cycles(1)
#define FLASH_ENABLE_WRITE_TIMEOUT  (TU32)45
#define FLASH_TIMEOUT               (TU32)4080
#define FLASH_ERASE_TIMEOUT         (TU32)100

/*============================================================================================
 *         Local new types declaration
 * ===========================================================================================*/
/*============================================================================================
 *         Loacal Variables declaration
 * ===========================================================================================*/
static TU08 tx_instruction_frame[260];      //frame transmitted to flash
static TU08 flash_mode = FLASH_NORMAL_MODE;

TenumSPI_CfgPort tenumspi_cfgport_flash = SPI_UCB1;


TstSPI_cfgParameters tstspi_cfgparameters_flash;

//TstSPI_cfgParameters* tstspi_cfgparameters_flash_ptr;
//tstspi_cfgparameters_flash_ptr = &tstspi_cfgparameters_flash;
/*============================================================================================
 *         Local functions declaration
 * ===========================================================================================*/
TU16 FLASH_Form_Instruction(TU08 Instruction , TU08 * Address , TU08 * Data_Array , TU16 Data_length);
TU08 FLASH_Address_Avaliable(TU08 * Address);
TU08 FLASH_Read_Status_Register(TU08 Register_Number, TU08* status_register_value);
TU08 FLASH_Avaliable();
TU08 FLASH_Enable_Write();


/*============================================================================================
 * Function Name  FLASH_Form_Instruction
 * ===========================================================================================*/
/*!
* @brief     THis function is to form the request frame format that will be send to the flash memory
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    Request frame length
* @param     Instruction set value
             Address in the Flash memory
             pointer to Data_Array
             Data_length
*/
TU16 FLASH_Form_Instruction(TU08 Instruction , TU08 * Address , TU08 * Data_Array , TU16 Data_length)
{
  /*could you please Add your code here with doxgen format */
  //------------------request frame format--------------------------------------
  //Instruction | Address (3byte) for write and read data | Data (for write data)
  TU16 i = 0 ;
  tx_instruction_frame[i] = Instruction;
  i = 1 ;
  if(Address != '\0')
  {
    tx_instruction_frame[i++] =  Address[2];
    tx_instruction_frame[i++] =  Address[1];
    tx_instruction_frame[i++] =  Address[0];
  }
  if(Data_length != 0)
  {
    memcpy(&tx_instruction_frame[i] , Data_Array , Data_length);
    i += Data_length;
  }
  return i ;
}
/*============================================================================================
 * Function Name  FLASH_Address_Avaliable
 * ===========================================================================================*/
/*!
* @brief     THis function is test if the address is avaliable in the flash memory
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    the state of the address if it avaliable or not
* @param     Address in the Flash memory
*/
TU08 FLASH_Address_Avaliable(TU08 * Address)
{
  //block#0 start address = 0x000000h and block#127 end address=0x7fffffh
  TU08 return_status = ADDRESS_UNAVALIABLE;
  if(Address[2] > 0x7F)
  {
    return_status = ADDRESS_UNAVALIABLE;
  }
  else
  {
    return_status = ADDRESS_AVALIABLE;
  }
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_Read_Status_Register
 * ===========================================================================================*/
/*!
* @brief     THis function is used to read status register 1 or status register 2
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 TRUE in success, FALSE other
* @param     Register_Number
* @param   The register value
*/
TU08 FLASH_Read_Status_Register(TU08 Register_Number, TU08* status_register_value)
{
  TU16 length = 0 ;
  TU08 return_status = FLASH_READ_ERROR;
  if(Register_Number == 1)
  {
    length =  FLASH_Form_Instruction(READ_STATUS_REGISTER_1 , '\0' , '\0' , 0);
  }
  else if(Register_Number == 2)
  {
    length =  FLASH_Form_Instruction(READ_STATUS_REGISTER_2 , '\0' , '\0' , 0);
  }
  //low chip select
  FLASH_CS_LOW;
  if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
  {
    if(SPI_gReadByte(tenumspi_cfgport_flash, status_register_value) == NO_ERROR)
    {
      FLASH_CS_HIGH;
      return_status = NO_ERROR;
    }
    else
    {
      return_status = FLASH_READ_ERROR;
    }
  }
  else
  {
    return_status = FLASH_READ_ERROR;
  }
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_Avaliable
 * ===========================================================================================*/
/*!
* @brief     THis function is used to check that flash is busy or not
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    status that flash is busy or not
* @param     none
*/
TU08 FLASH_Avaliable()
{
  TU08 register_data = 0 ;
  TU08 return_status = FLASH_BUSY;
  return_status = FLASH_Read_Status_Register(STATUS_REGISTER_1 , &register_data) ;
  if(return_status == NO_ERROR)
  {
    if((register_data & 1) == 0)
    {
      return_status = FLASH_NOT_BUSY;
    }
    else
    {
      return_status = FLASH_BUSY;
    }
  }
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_Enable_Write
 * ===========================================================================================*/
/*!
* @brief     THis function is used to Enable the write process in the flash
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 TRUE in success, FALSE other
* @param     none
*/
TU08 FLASH_Enable_Write()
{
  TU32 counter = 0;
  TU16 length = 0;
  TU08 return_status = FLASH_WRITE_ERROR;
  while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_TIMEOUT))
  {
      delay_usec(500);
  }
  if(counter < FLASH_TIMEOUT)
  {
    FLASH_CS_LOW;
    length = FLASH_Form_Instruction(WRITE_ENABLE , '\0' , '\0' , 0);
    if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
    {
      FLASH_CS_HIGH;
      return_status = NO_ERROR;
    }
    else
      return_status = FLASH_WRITE_ERROR;
  }
  else
    return_status = FLASH_WRITE_ERROR;
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_Enable_Reset
 * ===========================================================================================*/
/*!
* @brief     THis function is used to Enable the reset
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 TRUE in success, FALSE other
* @param     none
*/
TU08 FLASH_Enable_Reset()
{
  TU16 length = 0;
  TU08 return_status = FLASH_RESET_ERROR;
  TU32 counter = 0;
  while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_TIMEOUT))
  {
      _delay_cycles(500);
  }
  if(counter < FLASH_TIMEOUT)
  {
    FLASH_CS_LOW;
    length = FLASH_Form_Instruction(RESET_ENABLE , '\0' , '\0' , 0);
    if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
    {
      FLASH_CS_HIGH;
      return_status = NO_ERROR;
    }
    else
    {
      return_status = FLASH_RESET_ERROR;
    }
  }
  else
    return_status = FLASH_RESET_ERROR;
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_Write_Status_Register
 * ===========================================================================================*/
/*!
* @brief     THis function is used to write the two status register in the flash
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 TRUE in success, FALSE other
* @param     Register_1 value
             Register_2 value
*/
TU08 FLASH_Write_Status_Register(TU08 Register_1 , TU08 Register_2)
{
  TU08 data[2] ;
  TU16 length = 0;
  TU08 return_status = FLASH_WRITE_ERROR;
  TU32 counter = 0;
  data[0] = Register_1;
  data[1] = Register_2;
  if(FLASH_Enable_Write() == NO_ERROR)
  {
    while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_ENABLE_WRITE_TIMEOUT))
    {
        delay_usec(500);
    }
    if(counter < FLASH_ENABLE_WRITE_TIMEOUT)
    {
        FLASH_CS_LOW;
        length = FLASH_Form_Instruction(WRITE_STATUS_REGISTER , '\0' ,  data , 2);
        if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length)  == NO_ERROR)
        {
          FLASH_CS_HIGH;
          return_status = NO_ERROR;
        }
        else
          return_status = FLASH_WRITE_ERROR;
    }
    else
        return_status = FLASH_WRITE_ERROR;
  }
  else
    return_status = FLASH_WRITE_ERROR;
  return return_status;
}

/*============================================================================================
 *         Global Functions
 * ===========================================================================================*/
/*============================================================================================
 * Function Name  FLASH_gInit
 * ===========================================================================================*/
/*!
* @brief     This function is responsible for initializing the FLASH
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 TRUE in success, FALSE else
* @param     none
*/
TU08 FLASH_gInit()
{
  /*could you please Add your code here with doxgen format */
 volatile TU08 return_status = FLASH_INIT_ERROR;
  tstspi_cfgparameters_flash.SPI_sysClk = (TU16)(16000 / 1000);        /* In MHZ*/
  tstspi_cfgparameters_flash.SPI_baudRate = 12000;      /* In Kbit/sec*/
  tstspi_cfgparameters_flash.SPI_phase = 1;                   /*0, Data is changed on the first UCLK edge and captured on
                                                 the following edge.1, Data is captured on the first UCLK edge
                                                 and changed on the following edge. */
  tstspi_cfgparameters_flash.SPI_polarity = 0;                /* 0, The inactive state is low. 1, The inactive state is high.*/
  tstspi_cfgparameters_flash.SPI_msbLsbFirst = 1;             /* 0, LSB first. 1, MSB first*/
  tstspi_cfgparameters_flash.SPI_7Bit8BMode = 0;              /* 0, 8-bit data. 1, 7bit*/
  tstspi_cfgparameters_flash.SPI_masterSlaveMode = 1;         /* 0, Slave mode. 1, Master mode*/
  tstspi_cfgparameters_flash.SPI_mode = 0;                    /* 00 3-pin SPI
                                 01 4-pin SPI with UCxSTE active high: Slave enabled when UCxSTE = 1
                                 10 4-pin SPI with UCxSTE active low: Slave enabled when UCxSTE = 0
                                 11 I2C mode, This option not vlid*/
  tstspi_cfgparameters_flash.SPI_syncAsyncMode = 1;           /* 0, Asynchronous mode. 1, Synchronous mode*/
  GPIO_gInitPin(CONFIG_FLASH_CS_PORT, CONFIG_FLASH_CS_PIN, CONFIG_FLASH_CS_MODE);
  GPIO_gSetPin(CONFIG_FLASH_CS_PORT, CONFIG_FLASH_CS_PIN);
  GPIO_gInitPin(CONFIG_FLASH_WP_PORT, CONFIG_FLASH_WP_PIN, CONFIG_FLASH_WP_MODE);

  if(SPI_gInit(tenumspi_cfgport_flash, &tstspi_cfgparameters_flash) == NO_ERROR)
  {
    //add delay 50
    delay_cycles(50);
    if(FLASH_Write_Status_Register(0x00, 0x00) == NO_ERROR)
    {
      return_status = NO_ERROR;
    }
    else
      return_status = FLASH_INIT_ERROR;
  }
  else
    return_status = FLASH_INIT_ERROR;
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_gDeinit
 * ===========================================================================================*/
/*!
* @brief   This function is responsible for deinitializing the FLASH
* @author  Mohamed Hamed Elsaidy
* @date    21/2/2016
* @version 1.0
* @retval  TU08 TRUE in success, FALSE else
* @param   none
*/
TU08 FLASH_gDeinit()
{
  return 0;
}
/*============================================================================================
 * Function Name  FLASH_gWrite
 * ===========================================================================================*/
/*!
* @brief     This function is used to write Data in page size in flash
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 TRUE in success, FALSE other
* @param     Address
             Data array
             Data_length
*/
TU08 FLASH_gWrite(TU08* Flash_Address , TU08 * Data , TU16 Data_length)
{
  TU16 length;
  TU08 return_status = FLASH_WRITE_ERROR;
  TU32 counter = 0;

  if(FLASH_Address_Avaliable(Flash_Address) == ADDRESS_AVALIABLE)
  {
    if(FLASH_Enable_Write() == NO_ERROR)
    {
      while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_ENABLE_WRITE_TIMEOUT))
      {
          delay_usec(500);
      }
      if(counter < FLASH_ENABLE_WRITE_TIMEOUT)
      {
        FLASH_CS_LOW;
        length = FLASH_Form_Instruction(WRITE_PAGE , Flash_Address , Data , Data_length);
        if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
        {
          FLASH_CS_HIGH;
          return_status = NO_ERROR;
        }
        else
          return_status = FLASH_WRITE_ERROR;
      }
      else
        return_status = FLASH_WRITE_ERROR;
    }
    else
      return_status = FLASH_WRITE_ERROR;
  }
  else
    return_status = ADDRESS_UNAVALIABLE;
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_gFastWrite
 * ===========================================================================================*/
/*!
* @brief     This function is used to write Data in page size in flash
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 TRUE in success, FALSE other
* @param     Address
             Data array
             Data_length
*/
TU08 FLASH_gFastWrite(TU08* Flash_Address , TU08 * Data , TU16 Data_length)
{
  TU16 length;
    TU08 return_status = FLASH_WRITE_ERROR;
  volatile TU32 counter = 0;

  if(FLASH_Address_Avaliable(Flash_Address) == ADDRESS_AVALIABLE)
  {
    if(FLASH_Enable_Write() == NO_ERROR)
    {
      while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_ENABLE_WRITE_TIMEOUT))
      {
          delay_usec(500);
      }
      if(counter < FLASH_ENABLE_WRITE_TIMEOUT)
      {
        FLASH_CS_LOW;
        length = FLASH_Form_Instruction(WRITE_PAGE , Flash_Address , Data , Data_length);
        if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
        {
          FLASH_CS_HIGH;
          return_status = NO_ERROR;
        }
        else
          return_status = FLASH_WRITE_ERROR;
      }
      else
        return_status = FLASH_WRITE_ERROR;
    }
    else
      return_status = FLASH_WRITE_ERROR;
  }
  else
    return_status = ADDRESS_UNAVALIABLE;
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_gRead
 * ===========================================================================================*/
/*!
* @brief     This function is used to read a data from the flash
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 TRUE in success, FALSE else
* @param     Flash_Address The data address
* @param     dataPtr dataPtr
* @param     datalength Data length
*/
TU08 FLASH_gRead(TU08* Flash_Address, TU08* dataPtr, TU16 datalength)
{
  /*could you please Add your code here with doxgen format */
  TU16 length = 0 ;
  TU08 return_status = FLASH_READ_ERROR;
  TU32 counter = 0;

  if(FLASH_Address_Avaliable(Flash_Address) == ADDRESS_AVALIABLE)
  {
    while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_TIMEOUT))
    {
        delay_usec(500);
    }
    if(counter < FLASH_TIMEOUT)
    {
      FLASH_CS_LOW;
      length = FLASH_Form_Instruction(READ_DATA , Flash_Address , '\0' , 0);
      if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
      {
        if(SPI_gReadArray(tenumspi_cfgport_flash, dataPtr, datalength) == datalength)
        {
          FLASH_CS_HIGH;
          return_status = NO_ERROR;
        }
        else
          return_status = FLASH_READ_ERROR;
      }
      else
        return_status = FLASH_READ_ERROR;
    }
    else
      return_status = FLASH_READ_ERROR;
  }
  else
    return_status = ADDRESS_UNAVALIABLE;
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_gFastRead
 * ===========================================================================================*/
/*!
* @brief     This function is used to read a data from the flash
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 TRUE in success, FALSE else
* @param     Flash_Address The data address
* @param     dataPtr dataPtr
* @param     datalength Data length
*/
TU08 FLASH_gFastRead(TU08* Flash_Address, TU08* dataPtr, TU16 datalength)
{
  /*could you please Add your code here with doxgen format */
  TU16 length = 0 ;
  TU08 return_status = FLASH_READ_ERROR;
  TU08 dummy_data = 0;
  TU32 counter = 0;

  if(FLASH_Address_Avaliable(Flash_Address) == ADDRESS_AVALIABLE)
  {
    while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_TIMEOUT))
    {
        delay_usec(500);
    }
    if(counter < FLASH_TIMEOUT)
    {
      FLASH_CS_LOW;
      length = FLASH_Form_Instruction(FAST_READ_DATA , Flash_Address , &dummy_data , 1);
      if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
      {
        if(SPI_gReadArray(tenumspi_cfgport_flash, dataPtr, datalength) == datalength)
        {
          FLASH_CS_HIGH;
          return_status = NO_ERROR;
        }
        else
          return_status = FLASH_READ_ERROR;
      }
      else
        return_status = FLASH_READ_ERROR;
    }
    else
      return_status = FLASH_READ_ERROR;
  }
  else
    return_status = ADDRESS_UNAVALIABLE;
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_gSectorErase
 * ===========================================================================================*/
/*!
* @brief     This function is used to erase the FLASH sector
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @param     Flash_Address
* @retval    TU08 TRUE in success, FALSE else
*
*/
TU08 FLASH_gSectorErase(TU08* Flash_Address)
{
  /*could you please Add your code here with doxgen format */
  TU16 length ;
  TU08 return_status = FLASH_SECTOR_ERASE_ERROR;
  TU32 counter = 0;

  if(FLASH_Address_Avaliable(Flash_Address) == ADDRESS_AVALIABLE)
  {
    if(FLASH_Enable_Write() == NO_ERROR)
    {
      while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_ENABLE_WRITE_TIMEOUT))
      {
          delay_usec(500);
      }
      if(counter < FLASH_ENABLE_WRITE_TIMEOUT)
      {
        FLASH_CS_LOW;
        length = FLASH_Form_Instruction(ERASE_SECTOR , Flash_Address , '\0' , 0);
        if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
        {
          FLASH_CS_HIGH;
          return_status = NO_ERROR;
        }
        else
          return_status = FLASH_SECTOR_ERASE_ERROR;
      }
      else
        return_status = FLASH_SECTOR_ERASE_ERROR;
    }
    else
      return_status = FLASH_SECTOR_ERASE_ERROR;
  }
  else
    return_status = ADDRESS_UNAVALIABLE;
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_gFastSectorErase
 * ===========================================================================================*/
/*!
* @brief     This function is used to erase the FLASH sector
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @param     Flash_Address
* @retval    TU08 TRUE in success, FALSE else
*
*/
TU08 FLASH_gFastSectorErase(TU08* Flash_Address)
{
  /*could you please Add your code here with doxgen format */
  TU16 length ;
  TU08 return_status = FLASH_SECTOR_ERASE_ERROR;
  volatile TU32 counter = 0;

  if(FLASH_Address_Avaliable(Flash_Address) == ADDRESS_AVALIABLE)
  {
    if(FLASH_Enable_Write() == NO_ERROR)
    {
      while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_ENABLE_WRITE_TIMEOUT))
      {
          delay_usec(500);
      }
      if(counter < FLASH_ENABLE_WRITE_TIMEOUT)
      {
        FLASH_CS_LOW;
        length = FLASH_Form_Instruction(ERASE_SECTOR , Flash_Address , '\0' , 0);
        if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
        {
          FLASH_CS_HIGH;
          return_status = NO_ERROR;
        }
        else
          return_status = FLASH_SECTOR_ERASE_ERROR;
      }
      else
        return_status = FLASH_SECTOR_ERASE_ERROR;
    }
    else
      return_status = FLASH_SECTOR_ERASE_ERROR;
  }
  else
    return_status = ADDRESS_UNAVALIABLE;
  return return_status;
}

/*============================================================================================
 * Function Name  FLASH_gBlockErase
 * ===========================================================================================*/
/*!
* @brief     This function is used to erase the FLASH block
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @param     Address
* @retval    TU08 TRUE in success, FALSE else
*
*/
TU08 FLASH_gBlockErase(TU08* Flash_Address)
{
  /*could you please Add your code here with doxgen format */
  TU16 length ;
  TU08 return_status = FLASH_BLOCK_ERASE_ERROR;
  TU32 counter = 0;

  if(FLASH_Address_Avaliable(Flash_Address) == ADDRESS_AVALIABLE)
  {
    if(FLASH_Enable_Write() == NO_ERROR)
    {
      while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_ENABLE_WRITE_TIMEOUT))
      {
          delay_usec(500);
      }
      if(counter < FLASH_ENABLE_WRITE_TIMEOUT)
      {
        FLASH_CS_LOW;
        length = FLASH_Form_Instruction(ERASE_BLOCK , Flash_Address , '\0' , 0);
        if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
        {
          FLASH_CS_HIGH;
          return_status = NO_ERROR;
        }
        else
          return_status = FLASH_BLOCK_ERASE_ERROR;
      }
      else
        return_status = FLASH_BLOCK_ERASE_ERROR;
    }
    else
      return_status = FLASH_BLOCK_ERASE_ERROR;
  }
  else
    return_status = ADDRESS_UNAVALIABLE;
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_gChipErase
 * ===========================================================================================*/
/*!
* @brief     This function is used to erase all flash
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @param     none
* @retval    TU08 TRUE in success, FALSE else
*
*/
//recommedation don't use this function or you should wait 100 sec after use this function to deal with flash
TU08 FLASH_gChipErase()
{
  TU16 length ;
  TU08 return_status = FLASH_CHIP_ERASE_ERROR;
  TU32 counter = 0;
  if(FLASH_Enable_Write() == NO_ERROR)
  {
    while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_ENABLE_WRITE_TIMEOUT))
    {
        delay_usec(500);
    }
    if(counter < FLASH_ENABLE_WRITE_TIMEOUT)
    {
      FLASH_CS_LOW;
      length = FLASH_Form_Instruction(ERASE_CHIP , '\0' , '\0' , 0);
      if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
      {
        FLASH_CS_HIGH;
        counter = 0;
        while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_ERASE_TIMEOUT))
        {
            Delay_ms(1000);
        }
        if(counter < FLASH_ERASE_TIMEOUT)
        {
            return_status = NO_ERROR;
        }
        else
        {
            return_status = FLASH_CHIP_ERASE_ERROR;
        }

      }
      else
        return_status = FLASH_CHIP_ERASE_ERROR;
    }
    else
      return_status = FLASH_CHIP_ERASE_ERROR;
  }
  else
    return_status = FLASH_CHIP_ERASE_ERROR;
  return return_status;
}

/*============================================================================================
 * Function Name  FLASH_gPunInLPM
 * ===========================================================================================*/
/*!
* @brief     This function is uded to put the FLASH in a low power mode
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 TRUE in success, FALSE else
*/
TU08 FLASH_gPunInLPM(void)
{
  /*could you please Add your code here with doxgen format */
  TU16 length ;
  TU08 return_status = FLASH_ENTER_LPM_ERROR;
  TU32 counter = 0;
  while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_TIMEOUT))
  {
      delay_usec(500);
  }
  if(counter < FLASH_TIMEOUT)
  {
    FLASH_CS_LOW;
    length = FLASH_Form_Instruction(POWER_DOWN , '\0' , '\0' , 0);
    if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
    {
      FLASH_CS_HIGH;
      flash_mode = FLASH_LPM;
      return_status = NO_ERROR;
    }
    else
      return_status = FLASH_ENTER_LPM_ERROR;
  }
  else
    return_status = FLASH_ENTER_LPM_ERROR;
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_gReleaseLPM
 * ===========================================================================================*/
/*!
* @brief     This function is used to return the FLASH status to normal mode
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 TRUE in success, FALSE else
*/
TU08 FLASH_gReleaseLPM(void)
{
  /*could you please Add your code here with doxgen format */
  TU16 length ;
  TU08 return_status = FLASH_RELEASE_LPM_ERROR;
  TU32 counter = 0;
  while((FLASH_Avaliable() != FLASH_NOT_BUSY) && (counter++ < FLASH_TIMEOUT))
  {
      delay_usec(500);
  }
  if(counter < FLASH_TIMEOUT)
  {
    FLASH_CS_LOW;
    length = FLASH_Form_Instruction(RELEASE_POWER_DOWN , '\0' , '\0' , 0);
    if(SPI_gSendArray(tenumspi_cfgport_flash, tx_instruction_frame ,  length) == NO_ERROR)
    {
      FLASH_CS_HIGH;
      flash_mode = FLASH_NORMAL_MODE;
      return_status = NO_ERROR;
    }
    else
      return_status = FLASH_RELEASE_LPM_ERROR;
  }
  else
    return_status = FLASH_RELEASE_LPM_ERROR;
  return return_status;
}
/*============================================================================================
 * Function Name  FLASH_gGetStatus
 * ===========================================================================================*/
/*!
* @brief     This function is used to return the FLASH status, IN_POWER_MODE or in LOW_POWER_MODE
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 Get the FLASH status IN_POWER_MODE or in LOW_POWER_MODE
*/
TU08 FLASH_gGetStatus(void)
{
  /*could you please Add your code here with doxgen format */
  TU08 mode;
  mode = flash_mode;
  return mode;
}


TU08 testcase1(void)
{   volatile TU08 return_status = FLASH_READ_ERROR;
    TU08 testdatawrite [25];
    testdatawrite[0]=10;
    testdatawrite[1]=20;
    testdatawrite[2]=30;
    testdatawrite[3]=40;
    testdatawrite[4]=50;
    testdatawrite[5]=60;
    testdatawrite[6]=70;
    testdatawrite[7]=80;
    testdatawrite[8]=90;
    TU08 testaddwrite1 [4] = {
        0,0,0,0
    };
    TU08 testaddwrite2 [4] = {
        250,0,0,0
    };
    TU08 testaddwrite3 [4] = {
        30,0,0,0
    };
    //TU08 testaddread [4] = {
       // 250,0,0,0
    //};
    TU08 testdataread [20];
    if(FLASH_gInit()== 0)
    {
        // if(FLASH_gWrite(testadd , testdatawrite , 10) == 0)
        if(FLASH_gSectorErase(testaddwrite1)==0)
        {
            FLASH_gRead(testaddwrite1, testdataread, 25);
            if(FLASH_gWrite(testaddwrite3 , testdatawrite , 20) == 0)
            {
                FLASH_gRead(testaddwrite3 , testdataread, 25);
                FLASH_gWrite(testaddwrite2 ,testdatawrite , 20);
                return_status = FLASH_gRead(testaddwrite2 , testdataread, 25);
                FLASH_gRead(testaddwrite1 , testdataread, 25);
            }
        }
    }
    return return_status ;
}
/*void testcase2()
{
  TU08 testadd [4] = {
        0,0,0,0
    };
  TU08 testdataread [400];
  TU08 testdatawrite [400]={
  0,0,0,0,0,0,0,0,0,0,
  2,3,4,5,6,7,8,9,0,1,
  3,4,5,6,7,8,9,0,1,2,
  4,5,6,7,8,9,0,1,2,3,
  5,6,7,8,9,0,1,2,3,4,
  6,7,8,9,0,1,2,3,4,5,
  7,8,9,0,1,2,3,4,5,6,
  8,9,0,1,2,3,4,5,6,7,
  9,0,1,2,3,4,5,6,7,8,
  0,1,2,3,4,5,6,7,8,9,

  0 ,11,22,33,44,55,66,77,88,99,
  11,22,33,44,55,66,77,88,99,0 ,
  22,33,44,55,66,77,88,99,0 ,11,
  33,44,55,66,77,88,99,0 ,11,22,
  44,55,66,77,88,99,0 ,11,22,33,
  55,66,77,88,99,0 ,11,22,33,44,
  66,77,88,99,0 ,11,22,33,44,55,
  77,88,99,0 ,11,22,33,44,55,66,
  88,99,0 ,11,22,33,44,55,66,77,
  99,0 ,11,22,33,44,55,66,77,88,

  10,11,12,13,14,15,16,17,18,19,
  11,12,13,14,15,16,17,18,19,10,
  12,13,14,15,16,17,18,19,10,11,
  13,14,15,16,17,18,19,10,11,12,
  14,15,16,17,18,19,10,11,12,13,
  15,16,17,18,19,10,11,12,13,14,
  16,17,18,19,10,11,12,13,14,15,
  17,18,19,10,11,12,13,14,15,16,
  18,19,10,11,12,13,14,15,16,17,
  19,10,11,12,13,14,15,16,17,18,

  20,21,22,23,24,25,26,27,28,29,
  21,22,23,24,25,26,27,28,29,20,
  22,23,24,25,26,27,28,29,20,21,
  23,24,25,26,27,28,29,20,21,22,
  24,25,26,27,28,29,20,21,22,23,
  25,26,27,28,29,20,21,22,23,24,
  26,27,28,29,20,21,22,23,24,25,
  27,28,29,20,21,22,23,24,25,26,
  28,29,20,21,22,23,24,25,26,27,
  29,20,21,22,23,24,25,26,27,28

  };
  if(FLASH_gInit()== 0)
  {
    if(FLASH_gSectorErase(testadd)==0)
    {
      if(FLASH_gWrite(testadd , testdatawrite , 256) == 0)
      {
      FLASH_gRead(testadd, testdataread, 256);

      }

    }
  if(FLASH_gSectorErase(testadd)==0)
    {
      if(FLASH_gWrite(testadd , testdatawrite , 300) == 0)
      {
      FLASH_gRead(testadd, testdataread, 300);

      }

    }
  }
}*/
/*void testcase3()
{
  TU08 testadd [4] = {
              0,0x10,0x20,0
          };
  TU08 testadd1 [4] = {
          0xff,0x10,0x20,0
      };
  TU16 i,j=0;
  TU08 flag=0;
  TU08 testaddread [256];
  GPIO_gInitPin(PORT06, GPIO_PIN_3, GPIO_MODE_OUT_LOW);
  GPIO_gInitPin(PORT06, GPIO_PIN_4, GPIO_MODE_OUT_LOW);
  GPIO_gClrPin(PORT06, GPIO_PIN_3);
  GPIO_gClrPin(PORT06, GPIO_PIN_4);
  FLASH_gInit();
  if(FLASH_gSectorErase(testadd)==0)
  {
    GPIO_gSetPin(PORT06, GPIO_PIN_3);
    //FLASH_gWrite()
    for(i=0;i<16;i++)
    {
      if(FLASH_gRead(testadd, testaddread, 256)== 0)
      {
        for(j=0;j<256;j++)
        {
         if(testaddread[j]!=0xff)
         {
           flag=1;
           break;
         }

        }
        testadd[1]++;
      }
    }
  }
  if(flag == 0)
    GPIO_gSetPin(PORT06, GPIO_PIN_4);

}*/

/**
 *@}
 */
/**
 *@}
 */
unsigned  char FlashDateTestCmd[]      ="DATE:";
const  char FlashTimeTestCmd[]      ="TIME:";
TU16 FLASH_PAGE_LENGTH  = 256;
TU08 FLASH_FIRST_PAGE_ADDRESS[4]= { 0,0,0,0};
TU08 Test1;
TU08 Test;
void Flash_SaveClk(void)
{
    TU16 FLASH_PAGE_LENGTH  = 4;
    TU08 FLASH__Read_BUFFER[4];

    TU08 FLASH_FIRST_PAGE_ADDRESS[4]  = {0,0,0,0};
    TU08 FLASH_FIRST_PAGE_ADDRESS1[4] = {50,0,0,0};
    TU08 FLASH_FIRST_PAGE_ADDRESS2[4] = {100,0,0,0};
    TU08 FLASH_FIRST_PAGE_ADDRESS3[4] = {150,0,0,0};
    TU08 FLASH_FIRST_PAGE_ADDRESS4[4] = {200,0,0,0};
    TU08 FLASH_FIRST_PAGE_ADDRESS5[4] = {250,0,0,0};

    TU08 Reading_Day[4]     = {0,0,0,0};
    TU08 Reading_Month[4]   = {0,0,0,0};
    TU16 Reading_Year[4]    = {0,0,0,0};
    TU08 Reading_Hour[4]    = {0,0,0,0};
    TU08 Reading_Minute[4]  = {0,0,0,0};
    TU08 Reading_Second[4]  = {0,0,0,0};

    Calendar Calendarbuffer = RTC_C_getCalendarTime();

    Reading_Day[0] = Calendarbuffer.DayOfMonth;
    Reading_Month[0] = Calendarbuffer.Month;
    Reading_Year[0] = Calendarbuffer.Year;
    Reading_Hour[0] = Calendarbuffer.Hours;
    Reading_Minute[0] = Calendarbuffer.Minutes;
    Reading_Second[0] = Calendarbuffer.Seconds;

    if(FLASH_gSectorErase(FLASH_FIRST_PAGE_ADDRESS)==0)
    {
       if(FLASH_gWrite(FLASH_FIRST_PAGE_ADDRESS ,Reading_Day, FLASH_PAGE_LENGTH) == 0)
       {
         Test1 = FLASH_gRead(FLASH_FIRST_PAGE_ADDRESS,FLASH__Read_BUFFER,FLASH_PAGE_LENGTH);
         Test1 = Test1*1;
         TOL_SendOpticalUartByte(Reading_Day[0]);
       }
     if(FLASH_gSectorErase(FLASH_FIRST_PAGE_ADDRESS1)==0)
     {
       if(FLASH_gWrite(FLASH_FIRST_PAGE_ADDRESS1 ,Reading_Month, FLASH_PAGE_LENGTH) == 0)
        {
          Test1 = FLASH_gRead(FLASH_FIRST_PAGE_ADDRESS1,FLASH__Read_BUFFER,FLASH_PAGE_LENGTH);
          Test1 = Test1*1;
          TOL_SendOpticalUartByte(Reading_Month[0]);
          }
     }
       if(FLASH_gSectorErase(FLASH_FIRST_PAGE_ADDRESS2)==0)
       {
         if(FLASH_gWrite(FLASH_FIRST_PAGE_ADDRESS2 ,Reading_Year, FLASH_PAGE_LENGTH) == 0)
          {
              Test1 = FLASH_gRead(FLASH_FIRST_PAGE_ADDRESS2,FLASH__Read_BUFFER,FLASH_PAGE_LENGTH);
              Test1 = Test1*1;

              TOL_SendOpticalUartByte(Reading_Year[0]);
            }
       }
         if(FLASH_gSectorErase(FLASH_FIRST_PAGE_ADDRESS3)==0)
         {
           if(FLASH_gWrite(FLASH_FIRST_PAGE_ADDRESS3 ,Reading_Hour, FLASH_PAGE_LENGTH) == 0)
            {
              Test1 = FLASH_gRead(FLASH_FIRST_PAGE_ADDRESS3,FLASH__Read_BUFFER,FLASH_PAGE_LENGTH);
              Test1 = Test1*1;

              //TOL_SendOpticalTestControllerCmd(FlashTimeTestCmd,0);
              TOL_SendOpticalUartByte(Reading_Hour[0]);
              //TOL_SendOpticalUartByte(':');
              }
         }
           if(FLASH_gSectorErase(FLASH_FIRST_PAGE_ADDRESS4)==0)
           {
             if(FLASH_gWrite(FLASH_FIRST_PAGE_ADDRESS4 ,Reading_Minute, FLASH_PAGE_LENGTH) == 0)
              {
                  Test1 = FLASH_gRead(FLASH_FIRST_PAGE_ADDRESS4,FLASH__Read_BUFFER,FLASH_PAGE_LENGTH);
                  Test1 = Test1*1;

                  TOL_SendOpticalUartByte(Reading_Minute[0]);
                }
           }
             if(FLASH_gSectorErase(FLASH_FIRST_PAGE_ADDRESS5)==0)
                     {
                       if(FLASH_gWrite(FLASH_FIRST_PAGE_ADDRESS5 ,Reading_Second, FLASH_PAGE_LENGTH) == 0)
                        {
                          Test1 = FLASH_gRead(FLASH_FIRST_PAGE_ADDRESS5,FLASH__Read_BUFFER,FLASH_PAGE_LENGTH);
                          Test1 = Test1*1;

                          TOL_SendOpticalUartByte(Reading_Second[0]);
                          }
                     }


    }
}

void Flash_ReadClk(void)
{



     //unsigned char FLASH__Read_BUFFER[6];
    //Test1 = FLASH_gRead(FLASH_FIRST_PAGE_ADDRESS,FLASH__Read_BUFFER,FLASH_PAGE_LENGTH);
    //Test1 = Test1*1;
    //TOL_SendOpticalTestControllerCmd(FlashDateTestCmd,0);
    //TOL_SendOpticalUartByte(FLASH__Read_BUFFER);
     //_delay_cycles(T100MS);
    //TOL_SendOpticalUartByte('/');
    //TOL_SendOpticalTestControllerCmd(&FLASH__Read_BUFFER[1],0);
    //TOL_SendOpticalUartByte('/');
    //TOL_SendOpticalTestControllerCmd(&FLASH__Read_BUFFER[2],0);
}






