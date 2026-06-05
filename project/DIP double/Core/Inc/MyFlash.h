//
// Created by NH on 2026/5/22.
//
#include "main.h"
#ifndef DIP_MYFLASH_H
#define DIP_MYFLASH_H
#define FLASH_USER_START_ADDR 0x080E0000UL
void FLASH_EraseStorageSector(void);
void FLASH_SavePosition(int32_t pos1,int32_t pos2);
void FLASH_LoadPosition(int32_t* pos1,int32_t* pos2);
#endif //DIP_MYFLASH_H