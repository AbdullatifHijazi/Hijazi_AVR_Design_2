/***************************************************************************/
/*  Author   :   Abdellatif_Hijazi                                         */
/*  Date     :   26 JAN 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _MCAL_RTC_RTC_PRIVATE_H_
#define _MCAL_RTC_RTC_PRIVATE_H_





#define     RTC_BASE_ADDRESS        0x0C80

typedef struct {

 /*00h*/volatile    u8  RTC_RTCCTL0_L   ;   /*RTC control*/
 /*01h*/volatile    u8  RTC_RTCKEY      ;   /*RTC Key reg*/
 /*02h*/volatile    u8  RTC_RTCCTL1     ;   /*RTC control 1*/
 /*03h*/volatile    u8  RTC_RTCCTL3     ;   /*RTC control 1*/
 /*04h*/volatile    u16 RTC_RTCOCAL     ;   /*RTC offset calibration offset*/
 /*06h*/volatile    u16 RTC_RTCTCMP     ;   /*RTC temperature compensation */
 /*08h*/volatile    u16 RTC_RTCPS0CTL   ;   /*Real Time pre-scale timer 0 control */
 /*0Ah*/volatile    u16 RTC_RTCPS1CTL   ;   /*Real Time pre-scale timer 1 control */
 /*0Ch*/volatile    u8  RTC_RTC0PS      ;   /*Real time pre-scale timer 0 counter  */
 /*0Dh*/volatile    u8  RTC_RTC1PS      ;   /*Real time pre-scale timer 1 counter*/
 /*0Eh*/volatile    u16 RTC_RTCIV       ;   /*Real Time interrupt vector*/

 /*10h*/volatile    u8  RTC_RTCSEC      ;   /*Real Time Seconds */
 /*11h*/volatile    u8  RTC_RTCMIN      ;   /*Real Time Minutes */
 /*12h*/volatile    u8  RTC_RTCHOUR     ;   /*Real Time Hours*/
 /*13h*/volatile    u8  RTC_RTCDOW      ;   /*Real Time Day of week*/
 /*14h*/volatile    u8  RTC_RTCDAY      ;   /*Real Time Day of month*/
 /*15h*/volatile    u8  RTC_RTCMON      ;   /*Real time Month*/
 /*16h*/volatile    u16 RTC_RTCYEAR     ;   /*Real Time Year */ /*Hint: don't access year register in byte mode*/
 /*18h*/volatile    u8  RTC_RTCAMIN     ;   /*RTC Minutes Alarm */
 /*19h*/volatile    u8  RTC_RTCAHOUR    ;   /*RTC Hours Alarm */
 /*1Ah*/volatile    u8  RTC_RTCADOW     ;   /*RTC Day of week alarm*/
 /*1Bh*/volatile    u8  RTC_RTCADAY     ;   /*RTC Day of Month alarm*/
 /*1Ch*/volatile    u16 RTC_BIN2BCD     ;   /*Binary to BCD conversion register*/
 /*1Eh*/volatile    u16 RTC_BCD2BIN     ;   /*BCD to Binary conversion register*/

 /*20h*/volatile    u8  RTC_RTCTCCTL0   ;   /*RTC capture control 0*/
 /*21h*/volatile    u8  RTC_RTCTCCTL1   ;   /*RTC capture control 0*/
 /*22h*/volatile    u8  RTC_RTCCAP0CTL  ;   /*Tamper detect pin 0 control*/
 /*23h*/volatile    u8  RTC_RTCCAP1CTL  ;   /*Tamper detect pin 1 control*/

 /*24h~30h reserved bytes*/
            u8 DataFill[12] ;

/*30h*/volatile     u8  RTC_RTCSECBAK0  ;
/*31h*/volatile     u8  RTC_RTCMINBAK0  ;
/*32h*/volatile     u8  RTC_RTCHOURBAK0 ;
/*33h*/volatile     u8  RTC_RTCDAYBAK0  ;
/*34h*/volatile     u8  RTC_RTCMONBAK0  ;
/*35h*/volatile     u8  RTC_Data_Fill1  ;
/*36h*/volatile     u16 RTC_RTCYEARBAK0 ;
/*38h*/volatile     u8  RTC_RTCSECBAK1  ;
/*39h*/volatile     u8  RTC_RTCMINBAK1  ;
/*3Ah*/volatile     u8  RTC_RTCHOURBAK1 ;
/*3Bh*/volatile     u8  RTC_RTCDAYBAK1  ;
/*3Ch*/volatile     u8  RTC_RTCMONBAK1  ;
/*3Dh*/volatile     u8  RTC_Data_Fill2  ;
/*3Eh*/volatile     u16 RTC_RTCYEARBAK1 ;

}RTC_Reg_t;


#define     RTC_REGISTERS       ( (RTC_Reg_t*) RTC_BASE_ADDRESS )

#define     RTC_KEY             0xA500
#define     RTC_KEY_H           0xA5
#define     RTC_WRONG_KEY       0x00

#define     RTC_BINARY_FORMAT   0               /*year=2023  Actual in register ->2023 in binary*/
#define     RTC_HEX_FORMAT      RTCBCD          /*year=2023  Actual in register-> 0x2023*/



void (*RTC_FPTR[3])(void);

#endif /* 04_MCAL_RTC_RTC_PRIVATE_H_ */
