#ifndef __KEY_H__
#define __KEY_H__
#include "stdint.h"

extern uint8_t key_time;
void Key_Tick(void);
uint8_t Key_GetNum(void);
#endif