#include "Key.h"
unsigned char Key_Get()
{
  unsigned char temp = 0;

  P44 = 0;
  P42 = 1;
  P35 = 1;
  P34 = 1;
  if (P33 == 0)
    temp = 4;
  if (P32 == 0)
    temp = 109;
  if (P31 == 0)
    temp = 105;
  if (P30 == 0)
    temp = 101;

  P44 = 1;
  P42 = 0;
  P35 = 1;
  P34 = 1;
  if (P33 == 0)
    temp = 8;
  if (P32 == 0)
    temp = 100;
  if (P31 == 0)
    temp = 106;
  if (P30 == 0)
    temp = 102;

  P44 = 1;
  P42 = 1;
  P35 = 0;
  P34 = 1;
  if (P33 == 0)
    temp = 12;
  if (P32 == 0)
    temp = 13;
  if (P31 == 0)
    temp = 107;
  if (P30 == 0)
    temp = 103;
  
    P44 = 1;
    P42 = 1;
    P35 = 1;
    P34 = 0;
    if (P33 == 0) temp = 16;
    if (P32 == 0) temp = 17;
    if (P31 == 0) temp = 108;
    if (P30 == 0) temp = 104;
  
  return temp;
}