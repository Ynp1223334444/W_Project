//
// Created by NH on 2026/4/21.
//
#include "main.h"
#include "gpio.h"
#include "bsp_Encoder.h"
#include "tim.h"
#include "string.h"
#include "stdio.h"
#include "Key.h"
volatile uint8_t UARTFlag;
extern UART_HandleTypeDef huart6;
extern TIM_HandleTypeDef htim1;
extern uint8_t Key_Num;
extern uint8_t PID_Mode;
void bsp_Encoder_Start(void)//启动外部编码器定时器
{
    HAL_TIM_Encoder_Start(&htim4,TIM_CHANNEL_ALL);
}
void GetBspEncoderNum(int16_t count)//获取编码器的值
{
    count = __HAL_TIM_GET_COUNTER(&htim4);
    char str[16];
    sprintf(str, "%d", count);
    HAL_UART_Transmit_IT(&huart6, (uint8_t*)str, strlen(str));
}
int16_t SetMotPWM(void)//设置电机的值
{
    static uint16_t last_raw;
    static int16_t PWM;
    static uint8_t last_mode = 0;
    static uint8_t now_mode=0;
    if (Key_GetNum() == 2)
    {
        now_mode++;
        now_mode%= 2;
    }
    if (last_mode != now_mode)
    {
    char start[32]="change PWM:";
    char sta[5]="OK:";
        switch (now_mode)
        {
            case 0:  HAL_UART_Transmit_IT(&huart6, (uint8_t*)sta, strlen(sta));break;
            case 1:  HAL_UART_Transmit_IT(&huart6, (uint8_t*)start, strlen(start));break;
        }
        if (now_mode == 1)
        {
            last_raw=__HAL_TIM_GET_COUNTER(&htim4);
        }
    last_mode = now_mode;
    }
    if (now_mode == 1)
    {
        uint16_t now_raw;
        now_raw = __HAL_TIM_GET_COUNTER(&htim4);
        int16_t delta=now_raw-last_raw;
        last_raw=now_raw;
        PWM+=delta;
        //if (PWM>150) PWM=150;
        //if (PWM<-150) PWM=-150;
        static int16_t last_PWM;
        if (last_PWM != PWM)
        {
            bsp_Encoder_Send("PWM",PWM);
            last_PWM=PWM;
        }
    }
    return PWM;
}
void bsp_Encoder_Send(const char* prefx, float value)//串口发送数据
{
    static char str[30];
    sprintf(str, "%s%.2f\n", prefx,value);
    HAL_UART_Transmit(&huart6, (uint8_t*)str, strlen(str),HAL_MAX_DELAY);
}
void bsp_EncGiveNum(float* kp, float* ki, float* kd)
{
    static int16_t last_count = 0;
    int16_t count;
    int16_t delta;
    const float step = 0.01f;
    const float max_val = 5.0f;
    const float min_val = 0.0f;

    count = __HAL_TIM_GET_COUNTER(&htim4);
    delta = count - last_count;
    last_count = count;
    if (delta == 0) return;
    if (PID_Mode == 1)
    {
        *kp += delta * step;
        if (*kp > max_val) *kp = max_val;
        if (*kp < min_val) *kp = min_val;
        bsp_Encoder_Send("kp:", *kp);
    }
    else if (PID_Mode == 2)
    {
        *ki += delta * step;
        if (*ki > max_val) *ki = max_val;
        if (*ki < min_val) *ki = min_val;
        bsp_Encoder_Send("ki:", *ki);
    }
    else if (PID_Mode == 3)
    {
        *kd += delta * step;
        if (*kd > max_val) *kd = max_val;
        if (*kd < min_val) *kd = min_val;
        bsp_Encoder_Send("kd:", *kd);
    }
}
