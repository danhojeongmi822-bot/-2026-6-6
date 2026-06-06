#include "Key.h"
unsigned char Key_Get()
{
  unsigned char temp = 0;

  if (P33 == 0)
    temp |= 0x01;
  if (P32 == 0)
    temp |= 0x02;
  if (P31 == 0)
    temp |= 0x04;
  if (P30 == 0)
    temp |= 0x08;


  return temp;
}