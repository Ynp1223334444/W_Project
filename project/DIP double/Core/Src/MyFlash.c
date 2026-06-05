//
// Created by NH on 2026/5/22.
//
#include "stdio.h"
#include "main.h"
#include "MyFlash.h"
uint32_t MyFlash_ReadWord(uint32_t Address)
{
   return *((volatile uint32_t *)(Address));
}
uint16_t MyFlash_ReadHalfWord(uint32_t Address)
{
   return *((volatile uint16_t *)(Address));
}
uint8_t MyFlash_ReadByte(uint32_t Address)
{
   return *((volatile uint8_t *)(Address));
}
void MyFlash_EraseAllPages(void)
{
   HAL_FLASH_Unlock();
}
//擦除第11扇区的数据
void FLASH_EraseStorageSector(void)
{
   HAL_StatusTypeDef FLASH_Status;
   uint32_t SectorError=0;
   FLASH_EraseInitTypeDef EraseInitStruct = {0};
   HAL_FLASH_Unlock();
   EraseInitStruct.TypeErase = FLASH_TYPEERASE_SECTORS;
   EraseInitStruct.Sector = FLASH_SECTOR_11;
   EraseInitStruct.NbSectors = 1;
   EraseInitStruct.VoltageRange = FLASH_VOLTAGE_RANGE_3;
   FLASH_Status = HAL_FLASHEx_Erase(&EraseInitStruct, &SectorError);
   HAL_FLASH_Lock();
}
void FLASH_SavePosition(int32_t pos1,int32_t pos2)
{
  uint32_t addr = FLASH_USER_START_ADDR;
   uint32_t data[2];
   data[0] = (uint32_t)pos1;
   data[1] = (uint32_t)pos2;
   HAL_FLASH_Unlock();
   for (int i=0;i<2;i++)
   {
     addr+=4;
   }
   HAL_FLASH_Lock();
}
void FLASH_LoadPosition(int32_t* pos1,int32_t* pos2)
{
   uint32_t *p = (uint32_t*)FLASH_USER_START_ADDR;
   *pos1 = (int32_t)p[0];
   *pos2 = (int32_t)p[1];
}
