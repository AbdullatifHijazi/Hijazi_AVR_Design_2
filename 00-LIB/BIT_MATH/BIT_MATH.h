/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   14 April 2022                                             */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _LIB_BIT_MATH_BIT_MATH_H_
#define _LIB_BIT_MATH_BIT_MATH_H_

#define     SET_BIT(REG,BIT)            REG |=    1<<BIT
#define     CLEAR_BIT(REG,BIT)          REG &=  ~(1<<BIT)
#define     TOGGLE_BIT(REG,BIT)         REG ^=    1<<BIT
#define     READ_BIT(REG,BIT)           (REG>>BIT)&1
#define     WRITE_BIT(REG,BIT,VALUE)    REG=VALUE ? ( (REG) | (1<<(BIT) ) ) : ( (REG) & ( ~(1<<(BIT) ) ) )

#define     HWREG32(x)              (*((volatile u32 *)((u16)x)))
#define     HWREG16(x)              (*((volatile u16 *)((u16)x)))
#define     HWREG8(x)               (*((volatile u8 *)((u16)x)))





#endif /* 00_LIB_BIT_MATH_BIT_MATH_H_ */
