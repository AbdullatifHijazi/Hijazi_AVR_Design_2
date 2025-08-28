/***************************************************************************
     Author   :   Abdelrahman-Moussa
     Date     :   08 JULY 2023
     Version  :   V1.0
***************************************************************************/

#include    <strings.h>
#include    <STD_TYPES.h>



u8 FormNumericString(u8* TargetStr,u8* PreStr,s32 Num,u8*PostStr)
{
    u8 Size = 0,Index=0 ;

    if(PreStr!=NULL)
    {
        for(Index=0;PreStr[Index];Index++)
            TargetStr[Size++]=PreStr[Index];

    }
    if(Num <= -1)
    {
        TargetStr[Size++]='-';
        Num=~Num;
        Num++;
    }
    for(Index=0;Num;Index++)
    {
        TargetStr[Size++]=Num%10+'0';
        Num/=10;
    }
    u8 temp,i=0;
    Index=Size-Index;
    for(i=0 ; (i<<1)<Size-Index;i++)
    {
        temp=TargetStr[Index+i];
        TargetStr[Index+i]=TargetStr[Size-i-1];
        TargetStr[Size-i-1]=temp;
    }
    if(PostStr!=NULL)
    {
        for(Index=0;PostStr[Index];Index++)
            TargetStr[Size++]=PostStr[Index];
    }
    return Size;
}

