/***************************************************************************/
/*  Author   :   Abdelrahman Moussa                                        */
/*  Date     :   25 May 2022                                               */
/*  Version  :   V1.0                                                      */
/***************************************************************************/

#ifndef _LIB_UITLES_UTILES_H_
#define _LIB_UITLES_UTILES_H_

#define         _delay_us(x)        __delay_cycles((u64)(x)*25)
#define         _delay_ms(x)        __delay_cycles((u64)(x)*25000)

#define         ON                  1
#define         OFF                 0

#define __PRAGMA__(x) _Pragma(#x)

#define ISR(VECTOR,Handle_ISR) \
__PRAGMA__(vector = VECTOR) \
__interrupt void Handle_ISR(void)


#define         IS_NUMBER(x)            x>='0'&&x<='9'?1:0
#define         IS_LOWER_CASE(x)        x>='a'&&x<='z'?1:0
#define         IS_UPPER_CASE(x)        x>='A'&&x<='Z'?1:0



#define         T1US            25
#define         T2US            50
#define         T3US            75
#define         T4US            100
#define         T5US            125
#define         T6US            150
#define         T7US            175
#define         T8US            200
#define         T9US            225
#define         T10US           250
#define         T20US           500
#define         T50US           1250
#define         T100US          2500




#define         T1MS            25000
#define         T2MS            50000
#define         T3MS            75000
#define         T4MS            100000
#define         T5MS            125000
#define         T6MS            150000
#define         T7MS            175000
#define         T8MS            200000
#define         T9MS            225000
#define         T10MS           250000
#define         T20MS           500000
#define         T50MS           1250000
#define         T100MS          2500000




#endif /* 00_LIB_UITLES_UTILES_H_ */
