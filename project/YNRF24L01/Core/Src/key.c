#include "key.h"
#include "gpio.h"
uint8_t key_time;
uint8_t Key_Num;
uint8_t Key_GetState(void)
{
   if(HAL_GPIO_ReadPin(GPIOD,GPIO_PIN_4)==SET)
   {
        return 0;
   }
   if(HAL_GPIO_ReadPin(GPIOD,GPIO_PIN_4)==RESET)
   {
        return 1;
   }
}
uint8_t Key_GetNum(void)
{
    uint8_t temp;
    temp=Key_Num;
    Key_Num=0;
    return temp;
}
void Key_Tick(void)
{
   static uint8_t count;
   static uint8_t now,last;
   count++;
   if(count>=20)
   {
    count=0;
    last=now;
    now=Key_GetState();
    if(now==0&&last!=0)
    {
    Key_Num=last;
    }
   }
}