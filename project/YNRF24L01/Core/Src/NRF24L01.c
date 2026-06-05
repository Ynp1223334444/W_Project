#include "main.h"
#include "spi.h"
#include "gpio.h"
#include "NRF24L01.h"
#include "OLED.h"
uint8_t NRFnum;
extern int16_t x,y;
extern SPI_HandleTypeDef hspi1;
extern SPI_HandleTypeDef hspi2;
uint8_t NRF24L01_RxAddress[5]={0x20,0x06,0x09,0x18,0x01};
#define NRF24L01_RX_PACKET_WIDTH    4
#define NRF24L01_TX_PACKET_WIDTH    4
uint8_t NRF24L01_TxAddress[5]={0x20,0x06,0x09,0x18,0x01};
uint8_t NRF24L01_TxPacket[NRF24L01_TX_PACKET_WIDTH];
uint8_t NRF24L01_RxPacket[NRF24L01_RX_PACKET_WIDTH];
void NR_1_CSN_1(void)
{
     HAL_GPIO_WritePin(GPIOD,GPIO_PIN_0,GPIO_PIN_SET); 
}
void NR_1_CE_1(void)
{
     HAL_GPIO_WritePin(GPIOD,GPIO_PIN_1,GPIO_PIN_SET); 
}
void NR_1_CSN_0(void)
{
     HAL_GPIO_WritePin(GPIOD,GPIO_PIN_0,GPIO_PIN_RESET); 
}
void NR_1_CE_0(void)
{
     HAL_GPIO_WritePin(GPIOD,GPIO_PIN_1,GPIO_PIN_RESET); 
}

//读写一个字节
uint8_t SPI_ReadWriteByte(uint8_t TxData)
{
     uint8_t Rxdata;
     HAL_SPI_TransmitReceive(&hspi1,&TxData,&Rxdata,1, 1000);       
 	return Rxdata;          		 	
}
//写寄存器指令
void NRF_WriteReg(uint8_t RegAddress,uint8_t Data)
{
   
  NR_1_CSN_0();
  SPI_ReadWriteByte(0x20|RegAddress);
  SPI_ReadWriteByte(Data);
  NR_1_CSN_1();
}
//读寄存器指令
uint8_t NRF_ReadReg(uint8_t RegAddress)
{
uint8_t data;
NR_1_CSN_0();
SPI_ReadWriteByte(0x00|RegAddress);
data=SPI_ReadWriteByte(0xFF);
NR_1_CSN_1();
return data;
}
//写多字节寄存器(写接收/发送地址)
void NRF24L01_WriteRegs(uint8_t RegAddress,uint8_t*DataArray,uint8_t Count)
{
    uint8_t i;
    NR_1_CSN_0();
    SPI_ReadWriteByte(0x20|RegAddress);
    for(i=0;i<Count;i++)
    {
     SPI_ReadWriteByte(DataArray[i]);   
    }
    NR_1_CSN_1();
}
//读多字节寄存器地址
void NRF24L01_ReadRegs(uint8_t RegAddress,uint8_t*DataArray,uint8_t Count)
{
    uint8_t i;
    NR_1_CSN_0();
    SPI_ReadWriteByte(0x00|RegAddress);
    for(i=0;i<Count;i++)
    {
    DataArray[i]=SPI_ReadWriteByte(0xFF);   
    }
    NR_1_CSN_1();
}
//写发送有效载荷
void NRF24L01_WriteTxPayload(uint8_t *DataArray,uint8_t Count)
{
    uint8_t i;
    NR_1_CSN_0();
    SPI_ReadWriteByte(0xA0);
    for(i=0;i<Count;i++)
    {
     SPI_ReadWriteByte(DataArray[i]);   
    }
    NR_1_CSN_1();
}
//读接收有效载荷
void NRF24L01_ReadRxPayload(uint8_t *DataArray,uint8_t Count)
{
    uint8_t i;
    NR_1_CSN_0();
    SPI_ReadWriteByte(0x61);
    for(i=0;i<Count;i++)
    {
     DataArray[i]=SPI_ReadWriteByte(0xFF);   
    }
    NR_1_CSN_1();
}
//清空发送FIFO
void NRF24L01_FlushTx(void)
{
     NR_1_CSN_0();
     SPI_ReadWriteByte(0xE1);
     NR_1_CSN_1();
}
//清空接收FIFO
void NRF24L01_FlushRx(void)
{
     NR_1_CSN_0();
     SPI_ReadWriteByte(0xE2);
     NR_1_CSN_1();
}
//读取状态寄存器
uint8_t NRF24L01_ReadStatus(void)
{
     uint8_t Status;
     NR_1_CSN_0();
     Status=SPI_ReadWriteByte(0xFF);
      NR_1_CSN_1();
      return Status;
}
//掉电模式
void NRF24L01_PowerDown(void)
{
     uint8_t Config;
      NR_1_CE_0();
      Config=NRF_ReadReg(0x00);
      Config&=~0x20;
     NRF_WriteReg(0x00,Config);
}
//接收模式
void NRF24L01_RxMode(void)
{
     uint8_t Config;
      NR_1_CE_0();
      Config=NRF_ReadReg(0x00);
      Config|=0x03;
     NRF_WriteReg(0x00,Config);
     NR_1_CE_1();
}
//发送模式
void NRF24L01_TxMode(void)
{
     uint8_t Config;
      NR_1_CE_0();
      Config=NRF_ReadReg(0x00);
      Config|=0x02;
      Config&=~0x01;
     NRF_WriteReg(0x00,Config);
     NR_1_CE_1();
}
//初始化
void NRF24L01_init(void)
{
     NRF_WriteReg(0x00,0x03);
     HAL_Delay(10);
     NRF_WriteReg(0x01,0x3F); 
     HAL_Delay(10);
     NRF_WriteReg(0x02,0x01);
     HAL_Delay(10);
     NRF_WriteReg(0x03,0x03);
     HAL_Delay(10);
     NRF_WriteReg(0x04,0x03);
     HAL_Delay(10);
     NRF_WriteReg(0x05,0x02);
     HAL_Delay(10);
     NRF_WriteReg(0x06,0x0E);
     HAL_Delay(10);
     NRF24L01_WriteRegs(0x0A,NRF24L01_RxAddress,5);
     NRF_WriteReg(0x11,NRF24L01_RX_PACKET_WIDTH);
     NRF24L01_RxMode();
     HAL_Delay(10);
}
//发送数据
void NRF24L01_Send(void)
{
uint8_t status;
NRF24L01_WriteRegs(0x10,NRF24L01_TxAddress,5);
NRF24L01_WriteTxPayload(NRF24L01_TxPacket,NRF24L01_TX_PACKET_WIDTH);
NRF24L01_WriteRegs(0x0A,NRF24L01_TxAddress,5); 

NRF24L01_TxMode();

while (1)
{
     status=NRF24L01_ReadStatus();
     if(status&0x20)
     { 
     break;
     }
     if(status&0x10)
     {
          break;
     }
}
     NRF_WriteReg(0x07,0x30);
     NRF24L01_FlushTx();
     NRF24L01_WriteRegs(0x0A,NRF24L01_RxAddress,5);
     NRF24L01_RxMode();
}
uint8_t NRF24L01_Receive(void)
{
uint8_t Status;
Status=NRF24L01_ReadStatus();
if(Status&0x40)
{
 NRF24L01_ReadRxPayload(NRF24L01_RxPacket,NRF24L01_RX_PACKET_WIDTH);
 NRF_WriteReg(0x07,0x40);
 NRF24L01_FlushRx();
 return 1;
}
return 0;
}


void NR_2_CSN_1(void)
{
     HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_SET); 
}
void NR_2_CE_1(void)
{
     HAL_GPIO_WritePin(GPIOD,GPIO_PIN_3,GPIO_PIN_SET); 
}
void NR_2_CSN_0(void)
{
     HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_RESET); 
}
void NR_2_CE_0(void)
{
     HAL_GPIO_WritePin(GPIOD,GPIO_PIN_3,GPIO_PIN_RESET); 
}

//读写一个字节
uint8_t SPI_ReadWriteByte_2(uint8_t TxData)
{
	uint8_t Rxdata;
  HAL_SPI_TransmitReceive(&hspi2,&TxData,&Rxdata,1, 1000);       
 	return Rxdata;          		 	
}
//写寄存器指令
void NRF_WriteReg_2(uint8_t RegAddress,uint8_t Data)
{
  
  NR_2_CSN_0();
  SPI_ReadWriteByte_2(0x20|RegAddress);
  SPI_ReadWriteByte_2(Data);
  NR_2_CSN_1();
}
//读寄存器指令
uint8_t NRF_ReadReg_2(uint8_t RegAddress)
{
uint8_t data;
NR_2_CSN_0();
SPI_ReadWriteByte_2(0x00|RegAddress);
data=SPI_ReadWriteByte_2(0xFF);
NR_2_CSN_1();
return data;
}
//写多字节寄存器(写接收/发送地址)
void NRF24L01_WriteRegs_2(uint8_t RegAddress,uint8_t*DataArray,uint8_t Count)
{
    uint8_t i;
    NR_2_CSN_0();
    SPI_ReadWriteByte_2(0x20|RegAddress);
    for(i=0;i<Count;i++)
    {
     SPI_ReadWriteByte_2(DataArray[i]);   
    }
    NR_2_CSN_1();
}
//读多字节寄存器地址
void NRF24L01_ReadRegs_2(uint8_t RegAddress,uint8_t*DataArray,uint8_t Count)
{
    uint8_t i;
    NR_2_CSN_0();
    SPI_ReadWriteByte_2(0x00|RegAddress);
    for(i=0;i<Count;i++)
    {
    DataArray[i]=SPI_ReadWriteByte_2(0xFF);   
    }
    NR_2_CSN_1();
}
//写发送有效载荷
void NRF24L01_WriteTxPayload_2(uint8_t *DataArray,uint8_t Count)
{
    uint8_t i;
    NR_2_CSN_0();
    SPI_ReadWriteByte_2(0xA0);
    for(i=0;i<Count;i++)
    {
     SPI_ReadWriteByte_2(DataArray[i]);   
    }
    NR_2_CSN_1();
}
//读接收有效载荷
void NRF24L01_ReadRxPayload_2(uint8_t *DataArray,uint8_t Count)
{
    uint8_t i;
    NR_2_CSN_0();
    SPI_ReadWriteByte_2(0x61);
    for(i=0;i<Count;i++)
    {
     DataArray[i]=SPI_ReadWriteByte_2(0xFF);   
    }
    NR_2_CSN_1();
}
//清空发送FIFO
void NRF24L01_FlushTx_2(void)
{
     NR_2_CSN_0();
     SPI_ReadWriteByte_2(0xE1);
     NR_2_CSN_1();
}
//清空接收FIFO
void NRF24L01_FlushRx_2(void)
{
     NR_2_CSN_0();
     SPI_ReadWriteByte_2(0xE2);
     NR_2_CSN_1();
}
//读取状态寄存器
uint8_t NRF24L01_ReadStatus_2(void)
{
     uint8_t Status;
     NR_2_CSN_0();
     Status=SPI_ReadWriteByte_2(0xFF);
      NR_2_CSN_1();
      return Status;
}
//掉电模式
void NRF24L01_PowerDown_2(void)
{
     uint8_t Config;
      NR_2_CE_0();
      Config=NRF_ReadReg_2(0x00);
      Config&=~0x20;
     NRF_WriteReg_2(0x00,Config);
}
//接收模式
void NRF24L01_RxMode_2(void)
{
     uint8_t Config;
      NR_2_CE_0();
      Config=NRF_ReadReg_2(0x00);
      Config|=0x03;
     NRF_WriteReg_2(0x00,Config);
     NR_2_CE_1();
}
//发送模式
void NRF24L01_TxMode_2(void)
{
     uint8_t Config;
      NR_2_CE_0();
      Config=NRF_ReadReg_2(0x00);
      Config|=0x02;
      Config&=~0x01;
     NRF_WriteReg_2(0x00,Config);
     NR_2_CE_1();
}
//初始化
void NRF24L01_init_2(void)
{
  NRF_WriteReg_2(0x00,0x08);
  NRF_WriteReg_2(0x01,0x3F);
  NRF_WriteReg_2(0x02,0x01);
  NRF_WriteReg_2(0x03,0x03);
  NRF_WriteReg_2(0x04,0x03);
  NRF_WriteReg_2(0x05,0x02);
  NRF_WriteReg_2(0x06,0x0E);
  NRF24L01_WriteRegs_2(0x0A,NRF24L01_RxAddress,5);
   NRF_WriteReg_2(0x11,NRF24L01_RX_PACKET_WIDTH);
   NRF24L01_RxMode_2();
}
//发送数据
void NRF24L01_Send_2(void)
{
uint8_t status;
NRF24L01_WriteRegs_2(0x10,NRF24L01_TxAddress,5);
NRF24L01_WriteTxPayload_2(NRF24L01_TxPacket,NRF24L01_TX_PACKET_WIDTH);
NRF24L01_WriteRegs_2(0x0A,NRF24L01_TxAddress,5); 

NRF24L01_TxMode_2();

while (1)
{
     status=NRF24L01_ReadStatus_2();
     if(status&0x20)
     {
      break;   
     }
     if(status&0x10)
     {      
          break;
     }
}
     NRF_WriteReg_2(0x07,0x30);
     NRF24L01_FlushTx_2();
     NRF24L01_WriteRegs_2(0x0A,NRF24L01_RxAddress,5);
     NRF24L01_RxMode_2();
}
uint8_t NRF24L01_Receive_2(void)
{
uint8_t Status;
Status=NRF24L01_ReadStatus_2();
if(Status&0x40)
{
 NRF24L01_ReadRxPayload_2(NRF24L01_RxPacket,NRF24L01_RX_PACKET_WIDTH);
 NRF_WriteReg_2(0x07,0x40);
 NRF24L01_FlushRx_2();
 return 1;
}
return 0;
}
void NRF_Tick(void)
{
    
   if(x==0&&y==0)
    {
    NRFnum++;
    if(NRFnum>=3000)
    {
     NRF24L01_PowerDown_2();
     NRF24L01_PowerDown();
     OLED_ShowString(3,3,"OVER");
    }
    }  
}