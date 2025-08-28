/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   19 May 2022                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

/*Include libraries*/
#include <STD_TYPES.h>
#include <UTILES.h>

#include <LCD_config.h>
#include <LCD_interface.h>
#include <LCD_private.h>

#include <../../04-MCAL/GPIO/GPIO_interface.h>
#include <../../04-MCAL/TIMER_A/TIMERA_interface.h>
#include <msp430f67461a.h>



static void LCD_voidDriveData0Signal(u8 copy_u8Signal)
{
    switch(copy_u8Signal)
    {
        case LCD_SIG_HIGH:  GPIO_voidSetPin(LCD_DATA0_PORT,LCD_DATA0_IO);     break;
        case LCD_SIG_LOW:   GPIO_voidClearPin(LCD_DATA0_PORT,LCD_DATA0_IO);   break;
        case LCD_SIG_TRI:   GPIO_voidClearPin(LCD_DATA0_PORT,LCD_DATA0_IO);   break;

    }
}
/***********************************************************************************/
static void LCD_voidDriveData1Signal(u8 copy_u8Signal)
{
    switch(copy_u8Signal)
    {
        case LCD_SIG_HIGH:  GPIO_voidSetPin(LCD_DATA1_PORT,LCD_DATA1_IO);     break;
        case LCD_SIG_LOW:   GPIO_voidClearPin(LCD_DATA1_PORT,LCD_DATA1_IO);   break;
        case LCD_SIG_TRI:   GPIO_voidClearPin(LCD_DATA1_PORT,LCD_DATA1_IO);   break;

    }
}
/***********************************************************************************/
static void LCD_voidDriveData2Signal(u8 copy_u8Signal)
{
    switch(copy_u8Signal)
    {
        case LCD_SIG_HIGH:  GPIO_voidSetPin(LCD_DATA2_PORT,LCD_DATA2_IO);     break;
        case LCD_SIG_LOW:   GPIO_voidClearPin(LCD_DATA2_PORT,LCD_DATA2_IO);   break;
        case LCD_SIG_TRI:   GPIO_voidClearPin(LCD_DATA2_PORT,LCD_DATA2_IO);   break;

    }
}
/***********************************************************************************/
static void LCD_voidDriveData3Signal(u8 copy_u8Signal)
{
    switch(copy_u8Signal)
    {
        case LCD_SIG_HIGH:  GPIO_voidSetPin(LCD_DATA3_PORT,LCD_DATA3_IO);     break;
        case LCD_SIG_LOW:   GPIO_voidClearPin(LCD_DATA3_PORT,LCD_DATA3_IO);   break;
        case LCD_SIG_TRI:   GPIO_voidClearPin(LCD_DATA3_PORT,LCD_DATA3_IO);   break;

    }
}

/***********************************************************************************/
static void LCD_voidDriveLcdData(u8 copy_u8Data)
{

    if( copy_u8Data & BIT0 )
        LCD_voidDriveData0Signal(LCD_SIG_HIGH);
    else
        LCD_voidDriveData0Signal(LCD_SIG_LOW);

    if( copy_u8Data & BIT1 )
        LCD_voidDriveData1Signal(LCD_SIG_HIGH);
    else
        LCD_voidDriveData1Signal(LCD_SIG_LOW);

    if( copy_u8Data & BIT2 )
        LCD_voidDriveData2Signal(LCD_SIG_HIGH);
    else
        LCD_voidDriveData2Signal(LCD_SIG_LOW);

    if( copy_u8Data & BIT3 )
        LCD_voidDriveData3Signal(LCD_SIG_HIGH);
    else
        LCD_voidDriveData3Signal(LCD_SIG_LOW);
}
/***********************************************************************************/

void LCD_voidSendByte(u8 copy_u8Byte , u8 copy_u8Type)
{
    u8 Local_u8UpperHalf = copy_u8Byte >> 4   ;         /* Shifting the upper 4 bits to send them first */
    u8 Local_u8LowerHalf = copy_u8Byte & 0X0F ;         /* clearing the upper 4 bits and leave the lower 4 bits*/
    if ( copy_u8Type == LCD_CMD )
    {
        LCD_voidSendCommand();                          /* for sending command clear RS pin*/
    }
    else if (copy_u8Type == LCD_DATA)
    {
        LCD_voidSendData();                             /*  for sending data set RS pin    */
    }
    LCD_voidDriveLcdData(Local_u8UpperHalf);            /*  Sending the upper half         */
    LCD_voidEnable();                                   /*  Enable Communication with LCD  */
    _delay_us(1);
    LCD_voidDisable();                                  /*  Disable communication with LCD */
    _delay_us(200);
    LCD_voidDriveLcdData(Local_u8LowerHalf);            /*  Sending the lower half of data */
    LCD_voidEnable();                                   /*  Enable Communication with LCD  */
    _delay_us(1);
    LCD_voidDisable();                                  /*  Disable communication with LCD */
    _delay_us(200);
}
/****************************************************/

void LCD_voidInit(void)
{
    LCD_PTR = NULLPTR ;                                  /* assign the pointer of the LCD to null*/
//    INTERRUPT_voidSetCallBack(INTERRUPT_TIMERA_CALLBACK, /* assign the call back of Timer A1 to use it instead of delays  */
//                             INTERRUPT_TIMERA1,
//                             voidTimerHandler);
    _delay_ms(100)  ;                                   /*  Waiting for the LCD to power on and the pins to settle */
    LCD_voidSendByte(0x00, LCD_CMD) ;
    LCD_voidSendByte(LCD_RETURN_HOME, LCD_CMD)  ;       /*  Sending return home command to return to the home position of the cursor */
    LCD_voidSendByte(LCD_DISPLAY_ON, LCD_CMD)   ;       /*  Sending the display on command */
    LCD_voidSendByte(LCD_SET_FUNCTION, LCD_CMD) ;       /*  set the function to 4 bits */
}

void LCD_voidGotoXY(u8 copy_u8CharIndex,u8 copy_u8LineIndex)
{   /* <<constraints>>
  x takes values between 0 & 15.
  y takes 0 or 1.
  */
//  if((x < 16)&(y<2))
//  {
//    CharacterNumber = x; //-LCDWriteString -LcdGotoXY
//    LineNumber = y; //-LCDWriteString -LcdGotoXY
//  }
  if(copy_u8CharIndex < 0x40 )
  {
    if(copy_u8LineIndex)
        copy_u8CharIndex|= 0x40;

    copy_u8CharIndex|= 0x80;

    LCD_voidSendByte(copy_u8CharIndex,LCD_CMD);
  }
}

void LCD_voidClear()
{
    GPIO_voidClearPin(GPIO_PORT02, GPIO_PIN_7);
    LCD_voidSendByte(LCD_CLEAR,LCD_CMD);                /*  Clear command takes about 1.64ms to execute */
    _delay_us(1600);
}

void LCD_voidWriteStringToLCD(const char* str)
{
    LCD_voidClear();
    char Local_u8StrIndex = 0   ;
    LCD_voidGotoXY(0,0)     ;               /*  Go to the first position on the LCD */

    for(Local_u8StrIndex = 0 ; str[Local_u8StrIndex] ; Local_u8StrIndex++)
    {
        if(str[Local_u8StrIndex] == LCD_NEW_LINE_SEGMENT)           /*  if there is \n go to line 2 */
            LCD_voidGotoXY(0,1);
        else if(str[Local_u8StrIndex] == LCD_TAB_SEGMENT)      /*  if there is \t print space */
            LCD_voidSendByte(' ',LCD_DATA);
        else
            LCD_voidSendByte(str[Local_u8StrIndex],LCD_DATA);   /*  printing the data on LCD  */
    }
//    LCD_voidClear();
}

void SendVoltagToLCD(unsigned int Voltage )
{
    unsigned char k = 0;
    char arr[6] = {0};
//    sprintf(arr,"%d",Voltage);

    while(arr[k]!= 0)
    {
        LCD_voidSendByte(arr[k] , LCD_DATA);
        k++;
    }
    //WriteStringToLcd((unsigned char*)arr) ;


}


/*Asynchronous Functions */
/***************************************************************************************************************************************************/
/*
 * in asynchronous LCD functions we use the timer instead of delays
 * in the timer we perform half byte each interrupt occurs until we reach the end of the string
 *
 * */

//#pragma CODE_SECTION(voidSendHalfByte,".Run_From_Ram")
static void voidSendHalfByte(u8 Copy_u8HalfByte , u8 Copy_u8Type )
{
    if( LCD_State == LCD_UPPER_HALF_STATE)
    {
        if ( Copy_u8Type == LCD_CMD )
            LCD_voidSendCommand();                           /* for sending command clear RS pin*/
        else if (Copy_u8Type == LCD_DATA)
            LCD_voidSendData();                              /* for sending data set RS pin */
    }
    LCD_voidDriveLcdData(Copy_u8HalfByte);                   /*  Sending the upper half */
    LCD_voidEnable();                                        /*  Enable Communication with LCD */
    _delay_us(1)  ;
    LCD_voidDisable();
}

void LCD_voidWriteStringToLCDAsynch(u8* Copy_u8Ptr)
{
    LCD_PTR = Copy_u8Ptr   ;                                     /*  Assign the pointer of displayed string to the LCD pointer   */
    LCD_BUSY = LCD_IS_BUSY ;                                     /*  rise the flag of LCD Busy to avoid any other function to use the function  */
    LCD_u8Index = LCD_START_COMMAND_INDEX        ;               /*  set the index of LCD to the start as an indication for the Handler  */
    LCD_State  = LCD_UPPER_HALF_STATE ;                          /*  set the state of LCD to the Upper Half State  */
    Upper_Half = LCD_GOTO_0_0_UPPER ;                            /*  assign the the upper half value to the command of go to 0,0   */
    Lower_Half = LCD_GOTO_0_0_LOWER ;                            /*  assign the the lower half value to the command of go to 0,0   */
    voidSendHalfByte(Upper_Half,LCD_CMD);                        /*  perform the upper half byte */
    LCD_State = LCD_LOWER_HALF_STATE ;                           /*  set the next state to the lower half */
    TIMERA_voidStartIntervalPeriodic(TIMERA1, LCD_DELAY_TICKS);  /*  Start the timer to generate an interrupt periodically every 100 uSec */
}


u8  LCD_u8IsBusy(void)
{
    return LCD_BUSY ;                                            /*  Indication for functions to use the LCD or Not */
}

//#pragma CODE_SECTION(voidTimerHandler,".Run_From_Ram")
void voidTimerHandler(void)
{
    switch(LCD_State)
    {
        case  LCD_UPPER_HALF_STATE:
            if( LCD_NEW_LINE_SEGMENT == LCD_PTR[LCD_u8Index] )    /* Check for new line requested */
            {
                Upper_Half = LCD_GOTO_0_1_UPPER ;                 /* assign the upper and lower half of */
                Lower_Half = LCD_GOTO_0_1_LOWER ;                 /* GOTO line 1 command  */
                voidSendHalfByte(Upper_Half,LCD_CMD);             /* perform the upper half byte of the command */
            }
            else
            {
                Upper_Half = LCD_PTR[LCD_u8Index] >> 4     ;     /* shift the data to right to get the upper half  */
                Lower_Half = LCD_PTR[LCD_u8Index]  & 0x0F  ;     /* anding the data with 0xF to get the lower half */
                voidSendHalfByte(Upper_Half,LCD_DATA)      ;     /* perform the upper half of the data */
            }
            LCD_State = LCD_LOWER_HALF_STATE ;                   /* Set the coming state to be Lower half */
            break;

        case LCD_LOWER_HALF_STATE:
            voidSendHalfByte(Lower_Half,LCD_DATA)      ;        /*  perform the lower half of the data */
            LCD_State = LCD_UPPER_HALF_STATE ;                  /*  set the coming state to be upper half */
            if(LCD_u8Index == LCD_START_COMMAND_INDEX)          /*  check if it the first time to get into the handler as it performing command go to 0,0*/
                LCD_u8Index = 0 ;                               /*  and set the index to the start of the pointer */
            else
                LCD_u8Index++ ;                                 /*  if not the first time to get into the handler increment the index of LCD */
            if(  LCD_STRING_SIZE  == LCD_u8Index )                   /*  check if we reach the end of the string */
            {
                TIMERA_voidStopTimer(TIMERA1);                  /*  if we reach the end Stop the timer */
                LCD_BUSY = LCD_IS_READY ;                       /*  clear the busy flag and LCD is ready to be used */
            }
            break;
    }
}
