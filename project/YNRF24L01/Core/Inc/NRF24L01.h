#ifndef __NRF24L01_H
#define __NRF24L01_H
void NR_1_CSN_1(void);
void NR_1_CE_1(void);
void NR_1_CSN_0(void);
void NR_1_CE_0(void);
void NR_2_CSN_1(void);
void NR_2_CE_1(void);
void NR_2_CSN_0(void);
void NR_2_CE_0(void);
void NRF_WriteReg(uint8_t RegAddress,uint8_t Data);
uint8_t NRF_ReadReg(uint8_t RegAddress);
uint8_t NRF24L01_Receive(void);
void NRF24L01_Send(void);
void NRF24L01_init(void);
void NRF24L01_Send_2(void);
uint8_t NRF24L01_Receive_2(void);
void NRF24L01_init_2(void);
void NRF24L01_PowerDown(void);
void NRF24L01_PowerDown_2(void);
void NRF_Tick(void);
#endif