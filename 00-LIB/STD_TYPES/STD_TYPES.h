/**********************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   14 April 2022                                             */
/*  Version  :   V1.0                                                      */
/**********************************************************************************/

#ifndef _LIB_STD_TYPES_STD_TYPES_H_
#define _LIB_STD_TYPES_STD_TYPES_H_


/* unsigned types*/

#define         NULLPTR         ((void*)0)
#define         TRUE                1
#define         FALSE               0

/***********************************************************************************/
typedef unsigned char       u8   ;
typedef unsigned short int  u16  ;
typedef unsigned long int   u32  ;
typedef unsigned long long  u64  ;
typedef  float      f32  ;

/*signed types */

typedef  signed char       s8   ;
typedef  signed short int  s16  ;
typedef  signed long int   s32  ;
typedef  signed long long  s64  ;

/***********************************************************************************/
#define T64US                       100
#define T60US                       100
#define T55US                       100
#define T70US                       100
#define T410US                      600
#define T480US                      600
/***********************************************************************************/
#define T05MS                       4000
#define T1_5MS                      12000
#define T1000MS                     7372800
#define T2000MS                     14745600
#define T3000MS                     22118400
#define T5000MS                     36864000
/***********************************************************************************/
#define STST_INIT                   50
#define STST_DUM1                   51
#define STST_DUM1_5                 71
#define STST_DUM2                   52
#define STST_DUM3                   53
#define STST_DUM3_5                 72
#define STST_DUM4                   54
#define STST_DUM5                   55
#define STST_DUM6                   56
#define STST_DUM7                   57
#define STST_DUM8                   58
#define STST_DUM9                   59
#define STST_DUM10                  60
#define STST_DUM11                  61
#define STST_DUM12                  62
#define STST_DUM13                  63
#define STST_DUM14                  64
#define STST_DUM15                  65
#define STST_DUM16                  66
#define STST_LED                    67
#define STST_LCD                    68
#define STST_BACK_LIGHT             69
#define STST_BUZZER                 70



/***********************************************************************
 * ERROR BIT POSITION
 **********************************************************************/

#define ERROR_CH1                   1
#define ERROR_CH2                   2
#define ERROR_CH3                   3
#define ERROR_CH4                   4
#define ERROR_CH5                   5
#define ERROR_CH6                   6
#define ERROR_CH7                   7
#define ERROR_CH8                   8
#define ERROR_CH9                   9
#define ERROR_CH10                  10
#define ERROR_CH11                  11
#define ERROR_CH12                  12
#define ERROR_CH13                  13
#define ERROR_CH14                  14
#define ERROR_CH15                  15
/***********************************************************************************/
#define ERROR_PASS_SWITCH           16
#define ERROR_FAIL_SWITCH           17
/***********************************************************************************/
#define ERROR_RELAY_1               18
#define ERROR_RELAY_2               19
#define ERROR_RELAY_3               20
#define ERROR_RELAY_4               21
#define ERROR_RELAY_5               22
#define ERROR_RELAY_6               23
#define ERROR_RELAY_7               24
/***********************************************************************************/
#define ERROR_OPTICAL               25
#define ERROR_RS485                 26
#define ERROR_VISUAL                27
#define ERROR_USB                   28
#define ERROR_RF                    29
/***********************************************************************************/
#define TEST_BUFFER_SIZE            10
#define SWITCHS_NUMBER              4
#define TAMPER_SWITCH               3
/***********************************************************************************/
#define TST_ID_STATE                1
#define TST_LOGIN_STATE             2
#define TST_SECUIRTY_STATE          3
#define TST_SELFTEST_STATE          4
#define TST_ID_RESPONSE_STATE       6
#define TST_LOGIN_RESPONSE_STATE    7
#define TST_SECUIRTY_RESPONSE_STATE 8
#define TST_SELFTEST_RESPONSE_STATE 9
#define TST_ACK_STATE               5
/***********************************************************************************/
#define BR_19200                    27
#define BR_9600                     79
#define BR_230400                   7      //7M

/***********************************************************************************/
#define BR_38400_8M                 182    //8M
#define BR_2400_8M                  204    //8M
#define TEST_BUFFER_SIZE            10
/***********************************************************************************/
#define TST_NONE                    0
#define TST_START_STATE             1
#define TST_VISUAL_INSPECT_STATE    2
#define TST_SELF_STATE              3
#define TST_POWER_STATE             4
#define TST_BATT_DIOD_STATE         5
#define TST_COMMUNCATION_STATE      6
#define TST_MEASUREMENT_STATE       7
#define TST_DIGITAL_IO_STATE        8
#define TST_PRISINTAION_STSTE       9
#define TST_TEST_RESULT             10
#define TST_SWITCH_TEST             11
#define TST_EEPROM_STATE            12
#define TST_RELAY_STATE             13
#define TST_BATTERY_STATE           14
#define TST_RFID_STATE              15
#define TST_MAGNET_STATE            16
#define TST_OPTICAL_STATE           17
#define TST_CALIBRATION_JUMPER      18
#define TST_LCD                     19

/***********************************************************************************/

#define LengthOfArray sizeof(IdResponse)/sizeof(const char)
/***********************************************************************************/

u16 TestProcessResult;
u16 TestResult;
u8 TestResultBuffer[TEST_BUFFER_SIZE];
u8 TestResultIndex;

unsigned char OpticalTestFlag , OpticalTestcounter;
unsigned char RFTestFlag , RFTestcounter;
unsigned char USB_TestFlag , USB_Testcounter;
u8 Fun_Index;
u8 board_no;

/***********************************************************************************/
#define PowerTest                     2
#define MAGNET_PIN                    7
#define SWITCH1_PIN                   9
#define SWITCH2_PIN                   4
#define TEMP0_PIN                     5
#define TEMP1_PIN                     5
#define ERROR_12V_RS_RS485_H          16
#define ERROR_RS485_RECEIVER          26
#define ERROR_RS485_RECEIVER2         27
/***********************************************************************************/
unsigned char TestStatusFlag ;

/***********************************************************************************/

u8 TestState;
//
u8 TestSSubState ;
u8 NextState ;
u8 TestVar;
static unsigned char Result_Flag = 0;
u8 Rs1TestFlag , RS485Testcounter , Rs2TestFlag ;
const char MsgTestError[]/* = "ERR: "*/;

#define PowerTest                      2
#define MAGNET_PIN                     7
#define SWITCH1_PIN                    9
#define SWITCH2_PIN                    4
#define TEMP0_PIN                      5
#define TEMP1_PIN                      5
#define ERROR_12V_RS_RS485_H           16
#define ERROR_RS485_RECEIVER           26
#define ERROR_RS485_RECEIVER2          27

extern unsigned int result;
//void SWTimer_voidStop(SWTIMER_Type* Copy_ptrSWTimer);
/******************************************************************************/
unsigned char TestSubState /*= STST_INIT*/ ;
































#endif /* 00_LIB_STD_TYPES_STD_TYPES_H_ */
