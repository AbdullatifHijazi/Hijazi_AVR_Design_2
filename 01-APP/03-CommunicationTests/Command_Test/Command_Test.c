/*
 * Command_Test.c
 *
 *  Created on: Mar 12, 2023
 *      Author: abdulatif.hegazy
 */

#include <01-APP/10-FSM/FSM_TEST.h>
#include <STD_TYPES.h>
#include <intrinsics.h>
#include <LCD_interface.h>
#include "Command_Test.h"
#include <SERIAL_interface.h>

#include <SWTIMER_interface.h>
#include <USART_interface.h>
#include "UTILES.h"



const char MsgCommand_1[] = "RF_Test \n";
const char MsgCommand_2[] = "Wake_up";
const char MsgCommand_3[] = "Sleep";
const char MsgCommand_4[] = "Pass";
const char MsgCommand_5[] = "Fail";
const char MsgCommand_6[] = "===============";
const char MsgCommand_7[] = "===============";

/***********************************************************************************************************************************/
/******************************************** Function_Compare_Betwwen_Two_Command *************************************************/
/***********************************************************************************************************************************/
int Command_Compare_Test(char Command_1[] , char Command_2[])
{
    int Loop=0;

    while(Command_1[Loop]==Command_2[Loop])
    {
        if(Command_1[Loop]=='\0'||Command_2[Loop]=='\0')
            break;
        Loop++;
        LCD_voidWriteStringToLCD(MsgCommand_4);
    }
    if(Command_1[Loop]=='\0' && Command_2[Loop]=='\0')
    {
        LCD_voidWriteStringToLCD(MsgCommand_5);
        return 0;
    }

    else
    {
        LCD_voidWriteStringToLCD(MsgCommand_5);
        return -1;
    }
}
/***********************************************************************************************************************************/
/******************************************** Another_Function_Compare_Betwwen_Two_Command *****************************************/
/***********************************************************************************************************************************/
int Command_Compare(char Command_1[] , char Command_2[])
{
    int Loop , flag = 0;
    for(Loop = 0 ; Command_1[Loop]!='\0' ; Loop++)
    {
        if(Command_1[Loop]==Command_2[Loop])
        {
            flag = 1;
            LCD_voidWriteStringToLCD(MsgCommand_4);
        }
        else
        {
            flag = 0 ;
            LCD_voidWriteStringToLCD(MsgCommand_5);
            break ;
        }
    }
    return flag;
}

/***********************************************************************************************************************************/


//void RF_Test (void)
//{
//    switch(TestSSubState)
//    {
//    /**************SSTST_Init*****************/
//    case SSTST_INIT:
//        LCD_voidWriteStringToLCD(MsgCommand_1);
//        __delay_cycles(T100MS);
//        RFTestFlag = 1;
//        RFTestcounter = 0;
//        SetCommuncationPath(TTL_DIRCTION) ; // (TTL_DIRCTION);
//        __delay_cycles(T500MS);
//        /* Wake_UP Meter_1 && Sleep Meter_2*/
//        USART_voidSendString (UART2 , MsgCommand_2[]);
//        SWTimer_voidStart(&InstTestProcessTimer,10);
//        TestSSubState = SSTST_DUM1 ;
//        break;
//
//        /**************SSTST_DUM1*****************/
//    case SSTST_DUM1:
//        Command_Compare (MsgCommand_6[] , MsgCommand_7[]);
//        __delay_cycles(T50MS);
//        if(SWTimer_u8CheckOverflow(&InstTestProcessTimer))
//        {
//            SetErrorBitAddress(ERROR_RF);
//            SetCommuncationPath(DUT_COMM); // Device_Under_Testing
//            RFTestFlag = 0;
//            LCD_voidSendByte('\n' , LCD_DATA);
//            GoToNextProcess();
//        }
//        else if (RFTestcounter > 10) // Abdulrhman Mousa
//        {
//            RFTestcounter = 0;
//            RFTestFlag = 0;
//            SetCommuncationPath(DUT_COMM);
//            LCD_voidSendByte('\n' , LCD_DATA);
//            __delay_cycles(T1000MS);
//            GoToNextProcess();
//        }
//        TestSSubState = SSTST_DUM2 ;
//        break;
//    case SSTST_DUM2:
//
//
//
//
//
//
//
//
//
//
//
//    }
//}
//
