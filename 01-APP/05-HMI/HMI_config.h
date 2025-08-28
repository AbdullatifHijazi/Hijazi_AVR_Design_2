/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   11 MAR 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _APP_05_HMI_HMI_CONFIG_H_
#define _APP_05_HMI_HMI_CONFIG_H_


#define     CONFIG_MSG          "Configuration"

#define     ENABLE_SD_SCREEN_UPPER      "Enable"
#define     DISABLE_SD_SCREEN_UPPER     "Disable"
#define     SD_SCREEN_LOWER             "SD Card"

#define     PULSE_GENERATOR_UPPER       "Pulse"
#define     PULSE_GENERATOR_LOWER       "Generator"

#define     BURDINS_SCREEN              "Burdens"

#define     CALIBRATION_SCREEN_UPPER    "Calibration"
#define     CALIBRATION_SCREEN_LOWER    "Remove Loads"

#define     OFFSETS_MSG                 "Offsets"
/*Screens*/
typedef enum
{
    /**************Display Readings screens**********/
     FIRST_SCREEN       ,
     SCREEN_CURRENT_CH1= 0 ,
     SCREEN_CURRENT_CH2 ,
     SCREEN_CURRENT_CH3 ,
     SCREEN_CURRENT_CH4 ,
     SCREEN_CURRENT_CH5 ,
     SCREEN_CURRENT_CH6 ,
     SCREEN_CURRENT_CH7 ,

     SCREEN_DATE_TIME   ,
     SCREEN_VERSION     ,
     SCREEN_MAX_NO,
     /**********************************************/
     SCREEN_SD_CARD=0,
     SCREEN_PULSE_GENRATOR,
     SCREEN_BURDINS,
     SCREEN_CALIBRATE,
     SCREEN_OFFSETS,
     SCREEN_CONFIG_MAX

} MainScreen_t;
typedef enum
{
    /**************Display Readings Sub screens**********/

    /**********************SD Card Sub Screen*********************/
    SUBSCREEN_ENABLE,
    /********************** Burdens ********************************/
    SUBSCREEN_BURDEN_1,
    SUBSCREEN_BURDEN_2,
    SUBSCREEN_BURDEN_3,
    SUBSCREEN_BURDEN_4,
    SUBSCREEN_BURDEN_5,
    SUBSCREEN_BURDEN_6,
    SUBSCREEN_BURDEN_7,
    /******************** Pulse Generator*************************/

} SubScreen_t;

#endif /* 01_APP_05_HMI_HMI_CONFIG_H_ */
