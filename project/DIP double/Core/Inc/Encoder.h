//
// Created by NH on 2026/4/24.
//
#include "stdint.h"
#ifndef DIP_ENCODER_H
#define DIP_ENCODER_H
void EncoderStart(void);
int16_t EncoderGet(void);
void Encoder2Start(void);
int16_t Encoder2Get(void);
#endif //DIP_ENCODER_H