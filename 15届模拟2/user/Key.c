#include "Key.h"

unsigned char Key_Get()
{
    unsigned char Temp = 0;
    P44 = 0;P42 = 1;P35 = 1;P34 = 1;
    if(P33 == 0) Temp  = 4;
    if(P32 == 0) Temp = 5;
    if(P31 == 0) Temp = 6;
    if(P30 == 0) Temp = 7;
    P44 = 1;P42 = 0;P35 = 1;P34 = 1;
    if(P33 == 0) Temp  = 8;
    if(P32 == 0) Temp = 9;
    if(P31 == 0) Temp = 10;
    if(P30 == 0) Temp = 11;
    P44 = 1;P42 = 1;P35 = 0;P34 = 1;
    if(P33 == 0) Temp  = 12;
    if(P32 == 0) Temp = 13;
    if(P31 == 0) Temp = 14;
    if(P30 == 0) Temp = 15;
    P44 = 1;P42 = 1;P35 = 1;P34 = 0;
    if(P33 == 0) Temp  = 16;
    if(P32 == 0) Temp = 17;
    if(P31 == 0) Temp = 18;
    if(P30 == 0) Temp = 19;

    return Temp;
 }