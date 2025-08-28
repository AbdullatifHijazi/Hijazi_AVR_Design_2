/*
 *  FSM_TEST.c
 *  Created on: Feb 12, 2023
 *  Author: abdulatif.hegazy
 */
#include <01-APP/10-FSM/FSM_TEST.h>
#include <stdio.h>
#include <STD_TYPES.h>

#include <intrinsics.h>
#include <LCD_interface.h>
#include <LED_interface.h>
#include "../../03-HAL/04-Relays/RELAY_interface.h"
#include <string.h>
#include <stdio.h>
#include "../../03-HAL/06-Switches/Switches_interface.h"
#include <SWTIMER_interface.h>

//u8 Result_Flag = 0 ;
extern unsigned char TestSubState;
void (*PtrFunction[])(void)={
//                             ProcessAnalogTest,
//                             LED_TEST_void,
                             OpticalTest,
//                             ProcessRs485Test,
//                             ProcessSwitchsTest,
//                             ProcessRelayTest,
//                             BUZZER_TEST,
//                             RF_Test,
                             GetResult
};
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/

void SetCommuncationPath(unsigned char Dirction)
{
  if(Dirction == TTL_DIRCTION)
  {
//    SET_BIT(SERIAL_SELA_PORT,SERIAL_SELA_IO);   // 0b 111
//    SET_BIT(SERIAL_SELB_PORT,SERIAL_SELB_IO);
//    SET_BIT(SERIAL_SELC_PORT,SERIAL_SELC_IO);
//    Rs485Mode = 0 ;
  }
  else if(Dirction == RS485_DIRCTION )
  {
//    CLEAR_BIT(SERIAL_SELA_PORT,SERIAL_SELA_IO);     // 0b 110
//    SET_BIT(SERIAL_SELB_PORT,SERIAL_SELB_IO);
//    SET_BIT(SERIAL_SELC_PORT,SERIAL_SELC_IO);
    Rs485Mode =1 ;
  }

  else if(Dirction == RS232_DIRCTION )
  {
//    SET_BIT(SERIAL_SELA_PORT,SERIAL_SELA_IO);       // 0b 101
//    CLEAR_BIT(SERIAL_SELB_PORT,SERIAL_SELB_IO);
//    SET_BIT(SERIAL_SELC_PORT,SERIAL_SELC_IO);
//    Rs485Mode = 0 ;
  }

  else if(Dirction == OPTICAL_DIRCTION )
  {
//    CLEAR_BIT(SERIAL_SELA_PORT,SERIAL_SELA_IO);     //0b 100
//    CLEAR_BIT(SERIAL_SELB_PORT,SERIAL_SELB_IO);
//    SET_BIT(SERIAL_SELC_PORT,SERIAL_SELC_IO);
//    Rs485Mode = 0 ;
  }
  else if(Dirction == OX4_DIRCTION)
  {
//    SET_BIT(SERIAL_SELA_PORT,SERIAL_SELA_IO);    // 0b 011
//    SET_BIT(SERIAL_SELB_PORT,SERIAL_SELB_IO);
//    CLEAR_BIT(SERIAL_SELC_PORT,SERIAL_SELC_IO);
//    Rs485Mode = 0 ;
  }
  else if(Dirction == OX3_DIRCTION  )
  {
//    CLEAR_BIT(SERIAL_SELA_PORT,SERIAL_SELA_IO);       // 010
//    SET_BIT(SERIAL_SELB_PORT,SERIAL_SELB_IO);
//    CLEAR_BIT(SERIAL_SELC_PORT,SERIAL_SELC_IO);
//    Rs485Mode = 0 ;
  }

  else if(Dirction ==  OX2_DIRCTION)
  {
//    SET_BIT(SERIAL_SELA_PORT ,SERIAL_SELA_IO);     //001
//    CLEAR_BIT(SERIAL_SELB_PORT ,SERIAL_SELB_IO);
//    CLEAR_BIT(SERIAL_SELC_PORT ,SERIAL_SELC_IO);
//    Rs485Mode = 0 ;
  }
  else if(Dirction ==  OX1_DIRCTION )
  {
//    CLEAR_BIT(SERIAL_SELA_PORT ,SERIAL_SELA_IO);   // 000
//    CLEAR_BIT(SERIAL_SELB_PORT ,SERIAL_SELB_IO);
//    CLEAR_BIT(SERIAL_SELC_PORT ,SERIAL_SELC_IO);
//    Rs485Mode = 0 ;
  }
  // __delay_cycles(T100MS);
  //InitializeResponseData();
}

void InitializeTestControl(void)
{
    unsigned char i;
    for(i=0;i<TEST_BUFFER_SIZE;i++)
    {
        TestResultBuffer[i] = 0;
    }
    TestResultIndex = 0;
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
void ProcessTestResult(void)
{
    switch(TestSubState)
    {
    case STST_INIT:
        TestResultIndex = 0;
        TestSubState = STST_DUM1;
        break;
    case STST_DUM1:
        if(CheckPassSwitch() || CheckFailSwitch() )
        {

            RELAY_voidSetStatus(RELAY_PHASE_A , RELAY_CLOSE);
            RELAY_voidSetStatus(RELAY_PHASE_B , RELAY_CLOSE);
            RELAY_voidSetStatus(RELAY_PHASE_C , RELAY_CLOSE);
            __delay_cycles(T1000MS);
        }
        break;
    }
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
void ProcessInit(void)
{
    Fun_Index = 0;
    (PtrFunction[Fun_Index])();
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
void ProcessTestControl(void)
{
    if (Result_Flag == 1)
    {
        //DisableSeialInterrupt();
        ProcessTestResult();
    }
    else if (Result_Flag == 0)
    {
        (*PtrFunction[Fun_Index])();
        ProcessSWTimer(&InstTestProcessTimer);
    }
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
void GetResult(void)
{
    Result_Flag = 1;
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
void GoToNextProcess(void)
{
    TestSubState = STST_INIT;
    (PtrFunction[++Fun_Index])();
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
void SetErrorBitAddress(unsigned char Position)
{
    if(Position < TEST_BUFFER_SIZE * 8)
        TestResultBuffer[Position>>3]|= (1 <<(Position & 0x07));
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
void IncremintOpticalTestCounter(void)
{
    OpticalTestcounter++;
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
void IncremintRFTestCounter(void)
{
    RFTestcounter++;
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
unsigned char GetOpticalTestFlag(void)
{
    return(OpticalTestFlag);
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/

/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
unsigned char GetRFTestFlag(void)
{
    return(RFTestFlag);
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
unsigned char GetRs1TestFlag(void)
{
    return(Rs1TestFlag);
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
void IncremintRS485TestCounter(void)
{
    RS485Testcounter++;
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
void DisplayResult(void)
{

    unsigned char Len,i,Error;
    char arr[35];
    strcpy_P(arr,MsgTestError);  /*  copy the errors to the array */
    if(GetErrorBitAddress(TestResultIndex)==0)
    {
        TestResultIndex = 0;
        Error = 0;
        for(i = 0; i < (TEST_BUFFER_SIZE*8);i++) /* loop on the MsgTestError to check for any error */
        {
            if(GetErrorBitAddress(i)) /* if there is any error break the loop and set there is an error and its index  */
            {
                Error = 1;
                TestResultIndex = i;
                break;
            }
        }
        if(Error==0) /* if there is no error write test pass on the LCD and turn on the green led and exit from the function */
        {
            LCD_voidWriteStringToLCD(MsgTestPass);
            LED_voidTurnOnPass();
            return;
        }
    }
    LED_voidTurnOffPass(); /* if you reached this section there is an error in the test so turn the green led */
    LED_voidTurnOnFail();    /* off and turn the red led on */
    strcpy_P(arr,MsgTestError);
    for(i = TestResultIndex;i<(TEST_BUFFER_SIZE*8);i++) /* starting from the index of the first error */
    {
        if(GetErrorBitAddress(i))
        {
            Len = strlen(arr);
            if((Len>14)&&(Len<17))
            {
                arr[Len]='\n';
                Len++;
                arr[Len]=0;
                sprintf(&arr[Len],"%d",i);
                strcat(arr,", ");
            }
            else if(Len < 27)
            {
                sprintf(&arr[Len],"%d",i);
                strcat(arr,", ");
            }
            else
            {
                arr[Len-1]=' ';
                arr[Len]='-';
                arr[Len+1]='>';
                arr[Len+2]=0;
                break;
                //Full;
            }
        }
    }
    Len = strlen(arr);
    if(i == (TEST_BUFFER_SIZE*8))
    {
        if((arr[Len-1]==',')||(arr[Len-1]=='>'))
            arr[Len-1]=0;
        TestResultIndex = 0;
    }
    else
    {
        TestResultIndex = i;
    }
    if(arr[Len-1] == ',')
        arr[Len-1]=0;
    LCD_voidWriteStringToLCD((const char*)arr);
}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
/* this function is meant to display the results of the test if there is no error it display Test pass or there is an error it displays it */
//void ProcessTestResult(void)
//{
//  switch(TestSubState)
//  {
//    case STST_INIT:
//     TestResultIndex = 0;
//     TestSubState = STST_DUM1;
//     DisplayResult();
//     break;
//    case STST_DUM1:
//     if(CheckPassSwitch() || CheckFailSwitch() )
//     {
//        DisplayResult();
//        RELAY_voidSetStatus(RELAY_1 , RELAY_CLOSE);
//        RELAY_voidSetStatus(RELAY_2 , RELAY_CLOSE);
//        RELAY_voidSetStatus(RELAY_3 , RELAY_CLOSE);
//        RELAY_voidSetStatus(RELAY_4 , RELAY_CLOSE);
//        __delay_cycles(T1000MS);
//     }
//     break;
//  }
//}
/******************************************************************************//******************************************************************************/
/******************************************************************************//******************************************************************************/
