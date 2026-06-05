#ifndef __NRF24L01_2_H
#define __NRF24L01_2_H

#include "NRF24L01_Define.h"

/*外部可调用全局数组***********/

extern uint8_t NRF24L01_TxAddress[];
extern uint8_t NRF24L01_TxPacket[];

extern uint8_t NRF24L01_RxAddress[];
extern uint8_t NRF24L01_RxPacket[];

/***********外部可调用全局数组*/


/*函数声明*********************/

/*指令实现*/
uint8_t NRF24L01_ReadReg_2(uint8_t RegAddress);
void NRF24L01_ReadRegs_2(uint8_t RegAddress, uint8_t *DataArray, uint8_t Count);
void NRF24L01_WriteReg_2(uint8_t RegAddress, uint8_t Data);
void NRF24L01_WriteRegs_2(uint8_t RegAddress, uint8_t *DataArray, uint8_t Count);
void NRF24L01_ReadRxPayload_2(uint8_t *DataArray, uint8_t Count);
void NRF24L01_WriteTxPayload_2(uint8_t *DataArray, uint8_t Count);
void NRF24L01_FlushTx_2(void);
void NRF24L01_FlushRx_2(void);
uint8_t NRF24L01_ReadStatus_2(void);

/*功能函数*/
void NRF24L01_PowerDown_2(void);
void NRF24L01_StandbyI_2(void);
void NRF24L01_Rx_2(void);
void NRF24L01_Tx_2(void);

void NRF24L01_Init_2(void);
uint8_t NRF24L01_Send_2(void);
uint8_t NRF24L01_Receive_2(void);
void NRF24L01_UpdateRxAddress_2(void);

/*********************函数声明*/


#endif



