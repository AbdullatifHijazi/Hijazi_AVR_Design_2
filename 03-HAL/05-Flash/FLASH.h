/**
 * @file    FLASH.h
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
/*============================================================================================
 *
 * ===========================================================================================*/
#ifndef _H_FLASH_H_
#define _H_FLASH_H_
/*============================================================================================
 *         Include files
 * ===========================================================================================*/
#include <STD_TYPES.h>
/*============================================================================================
 *         Local new types declaration
 * ===========================================================================================*/
#define CONDITION_TIMEOUT     (TU32)(250)  //3 msec
#define FLASH_TIMER_VALUE       50  /*multible of 10msec*/
#define STATUS_REGISTER_1     1
#define STATUS_REGISTER_2     2

//-------------------------------------------------------------
#define FLASH_NORMAL_MODE       15
#define FLASH_LPM           14
#define FLASH_RELEASE_LPM_ERROR     13
#define FLASH_ENTER_LPM_ERROR     12
#define FLASH_CHIP_ERASE_ERROR      11
#define FLASH_BLOCK_ERASE_ERROR     10
#define FLASH_SECTOR_ERASE_ERROR    9
#define FLASH_RESET_ERROR       8
#define FLASH_NOT_BUSY          7
#define FLASH_BUSY            6
#define FLASH_INIT_ERROR        5
#define FLASH_WRITE_ERROR       4
#define FLASH_READ_ERROR        3
#define ADDRESS_UNAVALIABLE       2
#define ADDRESS_AVALIABLE       1
#define NO_ERROR            0

#define FLASH_PAGE_SIZE       64
//-------------------------------------------------------------

typedef enum        //flash commands
{
  WRITE_ENABLE        = 0x06,     //to enable the following instructions: Write Disable, Page
  //Program, Sector Erase, Block Erase, Chip Erase and Write Status Register

  READ_DATA         = 0x03,     //allows one more data bytes to be sequentially read from the memory
  FAST_READ_DATA    = 0x0B,     //allows one more data bytes to be sequentially read from the memory at the highest possible frequency
  WRITE_PAGE        = 0x02,     //allows from one byte to 256 bytes (a page) of data to be programmed at
  //previously erased (FFh) memory locations.

  READ_STATUS_REGISTER_1  = 0x05,     //allow the 8-bit Status Register 1 to be read.

  READ_STATUS_REGISTER_2  = 0x35,     //allow the 8-bit Status Register 2 to be read.

  WRITE_STATUS_REGISTER   = 0x01,     //allows the Status Register to be written

  MANUFACTURE_DEVICE_ID   = 0x90,     //
  ERASE_SECTOR        = 0x20,
  ERASE_BLOCK         = 0xD8, // Erase 64 byte and 0x52 for 32byte
  ERASE_CHIP        = 0xC7, // there are other value = 0x60
  RESET_ENABLE        = 0x66,
  RESET           = 0x99,
  POWER_DOWN        = 0xB9,
  RELEASE_POWER_DOWN    = 0xAB,

} Instructions;

/*typedef enum
{
  ADDRESS_UNAVALIABLE = 0,          //address is not in the flash
  ADDRESS_AVALIABLE = 1           //address is in the flash
} Address_state;*/
/*============================================================================================
 *         Global Functions Prototype
 * ===========================================================================================*/
/** @addtogroup HAL
 *@{
 */
/** @addtogroup FLASH
 *@{
 */
/*============================================================================================
 * Function Name  FLASH_gInit
 * ===========================================================================================*/
/*!
* @brief   This function is responsible for initializing the FLASH
* @author  Mohamed Hamed Elsaidy
* @date    21/2/2016
* @version 1.0
* @retval  TU08 TRUE in success, FALSE else
* @param   none
*/
TU08 FLASH_gInit();
/*============================================================================================
 * Function Name  FLASH_gDinit
 * ===========================================================================================*/
/*!
* @brief   This function is responsible for deinitializing the FLASH
* @author  Mohamed Hamed Elsaidy
* @date    21/2/2016
* @version 1.0
* @retval  TU08 TRUE in success, FALSE else
* @param   none
*/
TU08 FLASH_gDeinit();

/*============================================================================================
 * Function Name  FLASH_gRead
 * ===========================================================================================*/
/*!
* @brief   This function is used to read a data from the EEORM
* @author  Mohamed Hamed Elsaidy
* @date    21/2/2016
* @version 1.0
* @retval  TU08 TRUE in success, FALSE else
* @param     Flash_Address the data address
* @param     dataPtr dataPtr
* @param     datalength Data length
*/
TU08 FLASH_gRead(TU08* Flash_Address, TU08* dataPtr, TU16 datalength);
/*============================================================================================
 * Function Name  FLASH_gFastRead
 * ===========================================================================================*/
/*!
* @brief     This function is used to read a data from the flash at the highest possible frequency
* @author    Mohamed Hamed Elsaidy
* @date      21/2/2016
* @version   1.0
* @retval    TU08 TRUE in success, FALSE else
* @param     Flash_Address The data address
* @param     dataPtr dataPtr
* @param     datalength Data length
*/
TU08 FLASH_gFastRead(TU08* Flash_Address, TU08* dataPtr, TU16 datalength);
/*============================================================================================
 * Function Name  FLASH_gWrite
 * ===========================================================================================*/
/*!
* @brief   This function is used to write a data to the FLASH
* @author  Mohamed Hamed Elsaidy
* @date    21/2/2016
* @version 1.0
* @retval  TU08 TRUE in success, FALSE else
* @param     Flash_Addresss the data addresss
* @param     dataPtr dataPtr
* @param     datalength Data length
*/
TU08 FLASH_gWrite(TU08* Flash_Address , TU08 * Data , TU16 Data_length);
/*============================================================================================
 * Function Name  FLASH_gFastWrite
 * ===========================================================================================*/
/*!
* @brief   This function is used to write a data to the FLASH
* @author  Mohamed Hamed Elsaidy
* @date    21/2/2016
* @version 1.0
* @retval  TU08 TRUE in success, FALSE else
* @param     Flash_Addresss the data addresss
* @param     dataPtr dataPtr
* @param     datalength Data length
*/
TU08 FLASH_gFastWrite(TU08* Flash_Address , TU08 * Data , TU16 Data_length);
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
TU08 FLASH_gSectorErase(TU08* Flash_Address);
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
TU08 FLASH_gFastSectorErase(TU08* Flash_Address);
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
TU08 FLASH_gBlockErase(TU08* Flash_Address);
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
TU08 FLASH_gChipErase();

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
TU08 FLASH_gPunInLPM(void);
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
TU08 FLASH_gReleaseLPM(void);
/*============================================================================================
 * Function Name  FLASH_gGetStatus
 * ===========================================================================================*/
/*!
* @brief   This function is used to return the FLASH status, IN_POWER_MODE or in LOW_POWER_MODE
* @author  Mohamed Hamed Elsaidy
* @date    21/2/2016
* @version 1.0
* @retval  TU08 Get the FLASH status IN_POWER_MODE or in LOW_POWER_MODE
*/
TU08 FLASH_gGetStatus(void);
TU08 testcase1(void);
void Flash_SaveClk(void);
void Flash_ReadClk(void);
/**
 *@}
 */
/**
 *@}
 */

#endif /*_H_FLASH_H_*/
