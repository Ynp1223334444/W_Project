//
// Created by NH on 2026/4/19.
//
#include "tim.h"
#include "main.h"
#include "gpio.h"
#define MOT1_PWM &htim2;
#define MOT1_CH TIM_Channel_1;
void Motor_Init(void)
{
HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
}
void Motor_SetPWM(int8_t pwm)
{
    if (pwm>=0)
    {
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_1,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_0,GPIO_PIN_SET);
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pwm);
    }
    if (pwm<=0)
    {
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_1,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_0,GPIO_PIN_RESET);
        __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1,-pwm);
    }
}