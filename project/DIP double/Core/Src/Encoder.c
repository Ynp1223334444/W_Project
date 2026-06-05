//
// Created by NH on 2026/4/24.
//
#include "Encoder.h"
#include "gpio.h"
#include  "main.h"
#include  <tim.h>
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim1;
void EncoderStart(void)
{
    HAL_TIM_Encoder_Start(&htim3,TIM_CHANNEL_ALL);
}
int16_t EncoderGet(void)
{
    int16_t temp;
    /*
     *读取编码器后编码器清零，读取编码器增量，定时读取增量也就是读取速度，累加速度，就是位置
     */
    temp = __HAL_TIM_GET_COUNTER(&htim3);
    __HAL_TIM_SET_COUNTER(&htim3,0);
    return temp;
}
void Encoder2Start(void)
{
    HAL_TIM_Encoder_Start(&htim1,TIM_CHANNEL_ALL);
}
int16_t Encoder2Get(void)
{
    int16_t temp;
    /*
     *读取编码器后编码器清零，读取编码器增量，定时读取增量也就是读取速度，累加速度，就是位置
     */
    temp = __HAL_TIM_GET_COUNTER(&htim1);
    __HAL_TIM_SET_COUNTER(&htim1,0);

    return temp;
}