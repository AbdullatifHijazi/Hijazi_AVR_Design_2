#include <STD_TYPES.h>
#include <ADC10_interface.h>
#include <FSM_TEST.h>
#include <GPIO_interface.h>
#include <INTERRUPT_interface.h>
#include <LCD_interface.h>

#include <SWTIMER_interface.h>
#include <TIMERA_interface.h>
#include <UCS_interface.h>
#include <UTILES.h>
#include <WDT_interface.h>

#include <USART_interface.h>

u16 Test_Adc;
SWTIMER_Type test ;
void handel(u8 ch);
void main(void)
{
    WDT_voidDisableWatchDogTimer();
    UCS_voidInitClock();
    INTERRUPT_voidEnableGlobalInterrupt();
    GPIO_voidInitAllPins();
    ADC10_voidInit();
    TIMERA_voidInit();
    SWTimer_voidInit();
    LCD_voidInit();
//    UART_CfgData ttl_init ={9600,UART_EIGHT_DATA_BITS,UART_NO_PARITY};
//    UART_CfgData Optical_init ={9600,UART_EIGHT_DATA_BITS,UART_NO_PARITY};
//    USART_voidInit(UART2,&ttl_init);
//    USART_voidSetReceiveCallBack(USART2_INTERRUPT, handel);
//    USART_voidEnableInterrupt(UART2, UART_RX_INTERRUPT_ENABLE);

    UART_CfgData USB_init ={9600,UART_EIGHT_DATA_BITS,UART_NO_PARITY};



    USART_voidInit(UART0,&USB_init);
    USART_voidSetReceiveCallBack(USART0_INTERRUPT, handel);
    USART_voidEnableInterrupt(UART0, UART_RX_INTERRUPT_ENABLE);

    while(1)
    {
        //        USART_voidSendString(UART2, "get rms 3\r\n");                  /* Volt_A         */
        //        _delay_ms(1000);
        //        USART_voidSendString(UART2, "get rms 4\r\n");                  /* Volt_B         */
        //        _delay_ms(1000);
        //        USART_voidSendString(UART2, "get rms 6\r\n");                  /* Current_A      */
        //        _delay_ms(1000);
        //        USART_voidSendString(UART2, "get rms 7\r\n");                  /* Current_B      */
        //        _delay_ms(1000);
        //        USART_voidSendString(UART2, "get rms 8\r\n");
        //        _delay_ms(1000);
        //        USART_voidSendString(UART2, "lcd fill ff\r\n");                /* LcdFill        */
        //        _delay_ms(500);
        //        USART_voidSendString(UART2, "lcd fill 00\r\n");                /* LcdErase       */
        //        _delay_ms(500);
        //        USART_voidSendString(UART2, "wq 400E0E30 40000000\r\n");       /* LEDTamper_ON   */
        //        _delay_ms(500);
        //        USART_voidSendString(UART2, "wq 400E0E34 40000000\r\n");       /* LEDTamper_OFF  */
        //        _delay_ms(500);
        //        USART_voidSendString(UART2, "wq 4800C000 80\r\n");             /* LEDActive_ON   */
        //        _delay_ms(500);
        //        USART_voidSendString(UART2, "wq 4800C004 80\r\n");             /* LEDActive_OFF  */
        //        _delay_ms(500);

        //    LCD_voidWriteStringToLCD("       R&D\nTOOLING  SECTION");
        //    _delay_ms(1000);
        //    ProcessInit();
        //    I2C_voidMasterInit();
        //    SWTimer_voidStart(&test,SECS(20));
        //    while(1)
        //    {
        //        ProcessRelayTest();
        //        ProcessAnalogTest();
        //        LED_TEST_void();
        //        RELAY_SELF_TEST_void();
        //        BUZZER_TEST();
        //        LCD_voidWriteStringToLCD("Finished Switch\n");
        //    }
        USART_voidSendByte(UART0, 0x55);
//        USART_voidSendString(UART0, "lcd fill ff\r\n");                /* LcdFill */
//        _delay_ms(10000);
//        USART_voidSendString(UART0, "get rms 3\r\n");                  /* Volt_A  */
        _delay_ms(100);
//        USART_voidSendString(UART1, "wq 48008004 8\r\n"); /* BuzzerStartTone */
//        _delay_ms(5000);
//
//        USART_voidSendString(UART1, "wq 48008008 8\r\n"); /* BuzzerStopTone  */
//        _delay_ms(5000);
    }
}
void handel(u8 ch)
{
    static u8 index = 0, buffer [30];
    buffer[index]=ch;
    index++;
}
