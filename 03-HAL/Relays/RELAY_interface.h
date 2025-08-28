/***************************************************************************/
/*  Author   :   Abdelrahman-Moussa                                        */
/*  Date     :   26 Jan 2023                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _HAL_RELAYS_RELAY_INTERFACE_H_
#define _HAL_RELAYS_RELAY_INTERFACE_H_


#define  RELAY_PHASE_A          1
#define  RELAY_PHASE_B          2
#define  RELAY_PHASE_C          3
#define  RELAY_1                4
#define  RELAY_2                5
#define  RELAY_3                6
#define  RELAY_4                7

#define  RELAY_OPEN             0
#define  RELAY_CLOSE            1



void RELAY_voidSetStatus(u8 Copy_u8Relay , u8 Copy_u8Status);

__inline void RELAY_1_OPEN(void)  ;
__inline void RELAY_2_OPEN(void)  ;
__inline void RELAY_3_OPEN(void)  ;
__inline void RELAY_4_OPEN(void)  ;
__inline void RELAY_1_CLOSE(void) ;
__inline void RELAY_2_CLOSE(void) ;
__inline void RELAY_3_CLOSE(void) ;
__inline void RELAY_4_CLOSE(void) ;

__inline void RELAY_PHASE_A_OPEN(void)  ;
__inline void RELAY_PHASE_B_OPEN(void)  ;
__inline void RELAY_PHASE_C_OPEN(void)  ;
__inline void RELAY_PHASE_A_CLOSE(void) ;
__inline void RELAY_PHASE_B_CLOSE(void) ;
__inline void RELAY_PHASE_C_CLOSE(void) ;
#endif /* 03_HAL_RELAYS_RELAY_INTERFACE_H_ */
