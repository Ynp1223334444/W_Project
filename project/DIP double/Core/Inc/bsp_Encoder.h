//
// Created by NH on 2026/4/21.
//

#ifndef DIP_BSP_ENCODER_H
#define DIP_BSP_ENCODER_H
#include "stdio.h"
#include "stdint.h"
extern volatile uint8_t UARTFlag;
void bsp_Encoder_Start(void);
void GetBspEncoderNum(int16_t count);
void bsp_Encoder_Send(const char* prefx,float value );
int16_t SetMotPWM(void);
void bsp_EncGiveNum(float* kp,float* ki,float* kd);
void bsp_Encoder_Send(const char* prefx, float value);
#endif //DIP_BSP_ENCODER_H