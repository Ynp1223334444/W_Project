//
// Created by NH on 2026/4/19.
//

#ifndef DIP_MOTOR_H
#define DIP_MOTOR_H
#include "stdint.h"
void Motor_SetPWM(float pwm);
void Motor_Init(void);
void Motor2_Init(void);
void Motor2_SetPWM(float pwm);
#endif //DIP_MOTOR_H