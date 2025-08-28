/*
 * FSM_TEST.h
 *
 *  Created on: Feb 12, 2023
 *      Author: abdulatif.hegazy
 */
#ifndef _SERVICES_FSM_FSM_TEST_H_
#define _SERVICES_FSM_FSM_TEST_H_

#define  STST_UP_SWITCH             25
#define  STST_DWN_SWITCH            26
#define  STST_Md_SWITCH             27
#define  STST_Tmp_SWITCH            28
#define  STST_CVR_SWITCH            29


#define  STST_MEASUREMENT_INIT      30
#define  STST_MEASUREMENT_DUM1      31
#define  STST_MEASUREMENT_DUM2      32
#define  STST_MEASUREMENT_DUM3      33

/************************************************************************/
#define SSTST_INIT                  0
#define SSTST_DUM1                  1
#define SSTST_DUM2                  2
#define SSTST_DUM3                  3
#define SSTST_DUM4                  4
#define SSTST_DUM5                  5
#define SSTST_DUM6                  6
#define SSTST_DUM7                  7
#define SSTST_DUM8                  8

#define MAX_DUT_OUTPUT              5
/************************************************************************/




/************************************************************************/
#define TTL_DIRCTION      'A'
#define RS485_DIRCTION    'B'
#define RS232_DIRCTION    'C'
#define OPTICAL_DIRCTION  'D'
#define OX4_DIRCTION      'E'
#define OX3_DIRCTION      'F'
#define OX2_DIRCTION      'G'
#define OX1_DIRCTION      'H'

#define DUT_COMM         OX1_DIRCTION


#define ERROR_SW_ST_ADD             30  /* switch 1
                                           switch 2
                                           switch 3
                                           switch 4  */



#define SALFTEST_IS_RUNNING #define SALFTEST_IS_FINSHED 'F' 'R'


/******************************************************************************/
#define LED_RED_ON                  1
#define LED_RED_OFF                 2
#define LED_GREEN_ON                3
#define LED_GREEN_OFF               4
/******************************************************************************/
#define SWITCH1                     0
#define SWITCH2                     1
#define TEMP0                       3
#define TEMP1                       2
/******************************************************************************/

//
const char MsgTestPass[] /*  = "   TEST PASS"*/;
unsigned char Rs485Flag;
char ResponseSt[30];
unsigned char Rs485Mode = 0 ;


void SetTestControl(unsigned char ,unsigned char ,unsigned char  );
void ProcessInit(void);
void SetCommuncationPath(unsigned char Dirction);
void ProcessTestControl(void);
void ProcessBatteryCurrentLowPowerTest(void);
void TestBattery(unsigned char);
void ProcessStartTest(void);
void ProcessPowerTest(void);
void ProcessAnsiProtocolTest(void);
void ProcessLedTest(void);
void ProcessBackLightTest(void);
void ProcessLcdTest(void);
void ProcessBuzzerTest(void);
void ProcessMagneticSwTest(void);
void ProcessSwitchsTest(void);
void ProcessGprsGroundTest(void);
void ProcessEepromTest(void);
void ProcessZeroCustomerTest(void);;
void ProcessOpticalTest(void);
void ProcessRs485Test(void);
void ProcessRelayTest(void);
void ProcessGprsTest(void);
void ProcessMeasurementTest(void);
void LoadMeasurementResult(void);
void ProcessTestResult(void);
void DisplayResult(void);
void ProcessBatteryTest(void);
void SendVoltagToDebager(unsigned int);

unsigned char GetErrorBitAddress(unsigned char);
void InitializeLedIo(void);
void IntilizeRelayTest(void);
void IntlilzeDutReset(void);
void InitCalibrationJumper(void);
void ProcessCalJumperTest(void);
void ProcessTestCalibrationJuper(void);
unsigned char ReturnSetTestControl (void);
void OpticalTest (void);
void  Process3PhaseTest (void);

void ReleaseDutReset(void);
void SetResultBits(void);
void ProcessBatteryCurrentOnPowerTest (void);
void EnableSeialInterrupt(void);
void DisableSeialInterrupt(void);
void SetTestStatusFlag(unsigned char );
unsigned char GetTestStatusFlag(void);
void SetTestResult(unsigned int);

void IncremintRFTestCounter(void);
unsigned char GetRFTestFlag(void);
/******************************************/
void SpainMeterCmd (void);
void LcdConfig (void);
//void LcdMessages( const char __flash* taxt);
void LEDTest (unsigned char led_status);
void SetTestResult(unsigned int Result);
unsigned int GetTestResult(void);
unsigned char CheckMagnetStatus(void);
unsigned char GetSwitchs (unsigned char switch_No);

unsigned char GetRs1TestFlag(void);
void IncremintRS485TestCounter(void);
__inline void LED_voidTurnOnPass (void);
void GetResult(void);
void SetErrorBitAddress(unsigned char );

void GoToNextProcess(void);

void InitializeTestControl(void);
void LED_TEST_void(void);
void BUZZER_TEST(void);
void ProcessAnalogTest(void);
void RELAY_SELF_TEST_void(void);

void ProcessTestResult(void);
void ProcessInit(void);
void ProcessTestControl(void);
void GetResult(void);
void GoToNextProcess(void);
void SetErrorBitAddress(unsigned char Position);

void IncremintOpticalTestCounter(void);
unsigned char GetOpticalTestFlag(void);

unsigned char GetRs1TestFlag(void);
void IncremintRS485TestCounter(void);
void ProcessTestResult(void);
void DisplayResult(void);


#endif /* 02_SERVICES_FSM_FSM_TEST_H_ */
