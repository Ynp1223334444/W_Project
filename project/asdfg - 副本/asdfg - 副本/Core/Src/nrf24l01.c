#include "gpio.h"
#include "NRF24L01.h"
//#include "OLED.h"
#include "spi.h"
 #include "stdio.h"
 #include "string.h"

 uint8_t INIT_ADDR[5]= {0x20,0x1A,0xB1,0xB1,0x01}; //节点地址

void NRF24L01_Init(uint8_t n)
{
	if(n==1) {
		Clr_NRF24L01_CE;
		Set_NRF24L01_CSN;
	}
	if(n==2) {
		Clr_NRF24L01_CE_2;
		Set_NRF24L01_CSN_2;
	}
	HAL_Delay(100);
}

uint8_t NRF24L01_Check(uint8_t n) {
	uint8_t buf[5] = {0XA5, 0XA5, 0XA5, 0XA5, 0XA5};
	uint8_t buf1[5];
	uint8_t i;
	NRF24L01_Write_Buf(n, SPI_WRITE_REG + TX_ADDR, buf, 5);
	NRF24L01_Read_Buf(n, TX_ADDR, buf1, 5);
	for(i = 0; i < 5; i++) {
		if(buf1[i] != 0XA5) return 1;
	}
	return 0;
}

uint8_t nRF24_SPI_Send_Byte(uint8_t n,uint8_t txdata)
{
	uint8_t rxdata;
	if(n==1) {
		HAL_SPI_TransmitReceive(&hspi2, &txdata, &rxdata, 1, 0x10);
	}
	if(n==2) {
		HAL_SPI_TransmitReceive(&hspi3, &txdata, &rxdata, 1, 0x10);
	}
	return rxdata;
}

uint8_t NRF24L01_Write_Reg(uint8_t n,uint8_t regaddr,uint8_t data)
{
	uint8_t status;
	if (n==1) {
		Clr_NRF24L01_CSN;
		status =nRF24_SPI_Send_Byte(n,regaddr);
		nRF24_SPI_Send_Byte(n,data);
		Set_NRF24L01_CSN;
	}
	if (n==2) {
		Clr_NRF24L01_CSN_2;
		status =nRF24_SPI_Send_Byte(n,regaddr);
		nRF24_SPI_Send_Byte(n,data);
		Set_NRF24L01_CSN_2;
	}
	return status;
}


uint8_t NRF24L01_Read_Reg(uint8_t n,uint8_t regaddr)
{
	uint8_t reg_val;
	if (n==1) {
		Clr_NRF24L01_CSN;
		nRF24_SPI_Send_Byte(n,regaddr);
		reg_val=nRF24_SPI_Send_Byte(n,0XFF);
		Set_NRF24L01_CSN;
	}
	if (n==2) {
		Clr_NRF24L01_CSN_2;
		nRF24_SPI_Send_Byte(n,regaddr);
		reg_val=nRF24_SPI_Send_Byte(n,0XFF);
		Set_NRF24L01_CSN_2;
	}
	return reg_val;
}

uint8_t NRF24L01_Read_Buf(uint8_t n,uint8_t regaddr,uint8_t *pBuf,uint8_t datalen)
{
	uint8_t status;
	if (n==1) {
		Clr_NRF24L01_CSN;
		status=nRF24_SPI_Send_Byte(n,regaddr);
		HAL_SPI_Receive(&hspi2, pBuf, datalen, 0x10);
		Set_NRF24L01_CSN;
	}
	if (n==2) {
		Clr_NRF24L01_CSN_2;
		status=nRF24_SPI_Send_Byte(n,regaddr);
		HAL_SPI_Receive(&hspi3, pBuf, datalen, 0x10);
		Set_NRF24L01_CSN_2;
	}
	return status;
}

uint8_t NRF24L01_Write_Buf(uint8_t n,uint8_t regaddr, uint8_t *pBuf, uint8_t datalen)
{
	uint8_t status;
	if (n==1) {
		Clr_NRF24L01_CSN;
		status = nRF24_SPI_Send_Byte(n,regaddr);
		HAL_SPI_Transmit(&hspi2, pBuf, datalen, 0x10);
		Set_NRF24L01_CSN;
	}
	if (n==2) {
		Clr_NRF24L01_CSN_2;
		status = nRF24_SPI_Send_Byte(n,regaddr);
		HAL_SPI_Transmit(&hspi3, pBuf, datalen, 0x10);
		Set_NRF24L01_CSN_2;
	}
	return status;
}

uint8_t NRF24L01_TxPacket(uint8_t n,uint8_t *txbuf)
{
	uint8_t state;
	if (n==1) {
		Clr_NRF24L01_CE;
		NRF24L01_Write_Buf(n,WR_TX_PLOAD,txbuf,TX_PLOAD_WIDTH);
		Set_NRF24L01_CE;
	//	OLED_ShowHexNum(2,1,state,4);
		uint32_t t=0;//启动发送
		while (1) {
			state=NRF24L01_Read_Reg(n,SPI_READ_REG+STATUS);
			if (state&(TX_OK|MAX_TX)) break;
			if (++t>0xFFFFF) return 0xFF;
		}//读取状态寄存器的值
		NRF24L01_Write_Reg(n,SPI_WRITE_REG+STATUS,state);      //清除TX_DS或MAX_RT中断标志
		if(state&MAX_TX)                                                 //达到最大重发次数
		{
			NRF24L01_Write_Reg(n,FLUSH_TX,0xff);               //清除TX FIFO寄存器
			return MAX_TX;
		}
		if(state&TX_OK)                                      //发送完成
		{
			return TX_OK;
		}
		return 0xff;                                         //其他原因发送失败
		Clr_NRF24L01_CE;
	}
	if (n==2) {
		Clr_NRF24L01_CE_2;
		NRF24L01_Write_Buf(n,WR_TX_PLOAD,txbuf,TX_PLOAD_WIDTH);
		Set_NRF24L01_CE_2;
		uint16_t t=0;//启动发送
		while (1) {
			state=NRF24L01_Read_Reg(n,SPI_READ_REG+STATUS);
			if (state&(TX_OK|MAX_TX)) break;
			if (++t>0xFFFFF) return 0xFF;
		}//读取状态寄存器的值
		NRF24L01_Write_Reg(n,SPI_WRITE_REG+STATUS,state);      //清除TX_DS或MAX_RT中断标志
		if(state&MAX_TX)                                                 //达到最大重发次数
		{
			NRF24L01_Write_Reg(n,FLUSH_TX,0xff);               //清除TX FIFO寄存器
			return MAX_TX;
		}
		if(state&TX_OK)                                      //发送完成
		{
			return TX_OK;
		}
		return 0xff;                                         //其他原因发送失败
		Clr_NRF24L01_CE;
	}
}

// uint8_t NRF24L01_TxPacket(uint8_t n,uint8_t *txbuf) {
// 	uint8_t state;
// 	if (n==1) {
// 		Clr_NRF24L01_CE;
//
// 		NRF24L01_Write_Reg(n, SPI_WRITE_REG+STATUS, 0x7E);
// 		NRF24L01_Write_Reg(n, FLUSH_TX, 0xFF);
//
// 		NRF24L01_Write_Buf(n,WR_TX_PLOAD,txbuf,TX_PLOAD_WIDTH); // 写入新数据
// 		Set_NRF24L01_CE; // 拉高CE触发发送
//
// 		uint32_t t=0;
// 		while (1) {
// 			state=NRF24L01_Read_Reg(n,SPI_READ_REG+STATUS);
// 			if (state&(TX_OK|MAX_TX)) break;
// 			if (++t > 0xFFFFF) {
// 				Clr_NRF24L01_CE;
// 				return state;
// 			}
// 		}
// 		Clr_NRF24L01_CE;
//
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+STATUS,state);
// 		if(state&MAX_TX) {
// 			NRF24L01_Write_Reg(n,FLUSH_TX,0xff);
// 			return MAX_TX;
// 		}
// 		if(state&TX_OK) {
// 			return TX_OK;
// 		}
// 		return 0xff;
// 	}
// }
// uint8_t NRF24L01_TxPacket(uint8_t n,uint8_t *txbuf)
// {
// 	uint8_t state;
// 	Clr_NRF24L01_CE;
// 	NRF24L01_Write_Buf(n,WR_TX_PLOAD,txbuf,TX_PLOAD_WIDTH);//写数据到TX BUF  32个字节
// 	Set_NRF24L01_CE;                                     //启动发送
// 	//while(READ_NRF24L01_IRQ!=0);                         //等待发送完成
// 	state=NRF24L01_Read_Reg(n,STATUS);                     //读取状态寄存器的值
// 	NRF24L01_Write_Reg(n,SPI_WRITE_REG+STATUS,state);      //清除TX_DS或MAX_RT中断标志
// 	if(state&MAX_TX)                                     //达到最大重发次数
// 	{
// 		NRF24L01_Write_Reg(n,FLUSH_TX,0xff);               //清除TX FIFO寄存器
// 		return MAX_TX;
// 	}
// 	if(state&TX_OK)                                      //发送完成
// 	{
// 		return TX_OK;
// 	}
// 	return 0xff;                                         //其他原因发送失败
// }


uint8_t NRF24L01_RxPacket(uint8_t n,uint8_t *rxbuf)
{
	uint8_t state;
	state=NRF24L01_Read_Reg(n,STATUS);                //读取状态寄存器的值
	if (n==1) {
		NRF24L01_Write_Reg(n,SPI_WRITE_REG+STATUS,state); //清除TX_DS或MAX_RT中断标志
		if(state&RX_OK)                                 //接收到数据
		{
			NRF24L01_Read_Buf(n,RD_RX_PLOAD,rxbuf,RX_PLOAD_WIDTH);//读取数据
			NRF24L01_Write_Reg(n,FLUSH_RX,0xff);          //清除RX FIFO寄存器
			return 0;
		}
		return 1;                                      //没收到任何数据
	}
	if (n==2) {
		NRF24L01_Write_Reg(n,SPI_WRITE_REG+STATUS,state); //清除TX_DS或MAX_RT中断标志
		if(state&RX_OK)                                 //接收到数据
		{
			NRF24L01_Read_Buf(n,RD_RX_PLOAD,rxbuf,RX_PLOAD_WIDTH);//读取数据
			NRF24L01_Write_Reg(n,FLUSH_RX,0xff);          //清除RX FIFO寄存器
			return 0;
		}
		return 1;                                      //没收到任何数据
	}
}

// void RX_Mode(uint8_t n, uint8_t numofslave)
// {
// 	uint8_t INIT_ADDR[5]= {0x20,0x1A,0xB1,0xB1,0x01}; //节点地址
// 	//INIT_ADDR[0]=numofslave;
// 	if (n==1) {
// 		Clr_NRF24L01_CE;
// 		//写RX节点地址
// 		NRF24L01_Write_Buf(n,SPI_WRITE_REG+RX_ADDR_P0,(unsigned char*)INIT_ADDR,RX_ADR_WIDTH);
// 		//使能通道0的自动应答
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+EN_AA,0x01);
// 		//使能通道0的接收地址
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+EN_RXADDR,0x01);
// 		//设置RF通信频率（频率计算公式：2400+RF_CH（MHZ））
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+RF_CH,40);
// 		//选择通道0的有效数据宽度
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+RX_PW_P0,RX_PLOAD_WIDTH);
// 		//设置TX发射参数,0db增益,2Mbps,低噪声增益开启
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+RF_SETUP,0x0f);
// 		//配置基本工作模式的参数;PWR_UP,EN_CRC,16BIT_CRC,PRIM_RX接收模式
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+CONFIG, 0x0f);
// 		//CE为高,进入接收模式
// 		Set_NRF24L01_CE;
// 	}
// 	if (n==2) {
// 		Clr_NRF24L01_CE_2;
// 		//写RX节点地址
// 		NRF24L01_Write_Buf(n,SPI_WRITE_REG+RX_ADDR_P0,(unsigned char*)INIT_ADDR,RX_ADR_WIDTH);
// 		//使能通道0的自动应答
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+EN_AA,0x01);
// 		//使能通道0的接收地址
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+EN_RXADDR,0x01);
// 		//设置RF通信频率（频率计算公式：2400+RF_CH（MHZ））
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+RF_CH,40);
// 		//选择通道0的有效数据宽度
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+RX_PW_P0,RX_PLOAD_WIDTH);
// 		//设置TX发射参数,0db增益,2Mbps,低噪声增益开启
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+RF_SETUP,0x0f);
// 		//配置基本工作模式的参数;PWR_UP,EN_CRC,16BIT_CRC,PRIM_RX接收模式
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+CONFIG, 0x0f);
// 		//CE为高,进入接收模式
// 		Set_NRF24L01_CE_2;
// 	}
// }

// void TX_Mode(uint8_t n,uint8_t numofslave) {
// 	if (n==1) {
// 		uint8_t INIT_ADDR[5]= {0x20,0x1A,0xB1,0xB1,0x01}; //节点地址
// 		//INIT_ADDR[0]=numofslave;
// 		Clr_NRF24L01_CE;
// 		NRF24L01_Write_Buf(n,SPI_WRITE_REG+TX_ADDR,(unsigned char*)INIT_ADDR,TX_ADR_WIDTH);
// 		NRF24L01_Write_Buf(n,SPI_WRITE_REG+RX_ADDR_P0,(unsigned char*)INIT_ADDR,RX_ADR_WIDTH);
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+EN_AA,0x01);
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+EN_RXADDR,0x01);
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+SETUP_RETR,0X1a);
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+RF_CH,40);
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+RF_SETUP,0x0f);
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+CONFIG, 0x0e);
// 	}
// 	if (n==2) {
// 		uint8_t INIT_ADDR[5]= {0x00,0x1A,0xB1,0xB1,0x01}; //节点地址
// 		//INIT_ADDR[0]=numofslave;
// 		Clr_NRF24L01_CE_2;
// 		NRF24L01_Write_Buf(n,SPI_WRITE_REG+TX_ADDR,(unsigned char*)INIT_ADDR,TX_ADR_WIDTH);
// 		NRF24L01_Write_Buf(n,SPI_WRITE_REG+RX_ADDR_P0,(unsigned char*)INIT_ADDR,RX_ADR_WIDTH);
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+EN_AA,0x01);
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+EN_RXADDR,0x01);
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+SETUP_RETR,0x1a);
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+RF_CH,40);
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+RF_SETUP,0x0f);
// 		NRF24L01_Write_Reg(n,SPI_WRITE_REG+CONFIG, 0x0e);
// 	}
// }

void RX_Mode(uint8_t n, uint8_t numofslave)
{
	uint8_t INIT_ADDR[5]= {0x20,0x1A,0xB1,0xB1,0x01}; // 避开0x00的强健地址

	if (n==1) { Clr_NRF24L01_CE; }
	if (n==2) { Clr_NRF24L01_CE_2; }

	// 写RX节点地址
	NRF24L01_Write_Buf(n,SPI_WRITE_REG+RX_ADDR_P0,(unsigned char*)INIT_ADDR,5);
	// 使能通道0的自动应答
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+EN_AA,0x01);
	// 使能通道0的接收地址
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+EN_RXADDR,0x01);
	// 【新增】强制设置地址宽度为 5 字节
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+SETUP_AW,0x03);
	// 设置RF通信频率 频道40
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+RF_CH,40);
	// 选择通道0的有效数据宽度
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+RX_PW_P0,8);
	// 【关键修改】设置1Mbps速率，降低对杜邦线供电的苛刻要求
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+RF_SETUP,0x01);
	// 配置基本工作模式的参数; PWR_UP, EN_CRC, 16BIT_CRC, PRIM_RX接收模式
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+CONFIG, 0x0f);

	if (n==1) { Set_NRF24L01_CE; }
	if (n==2) { Set_NRF24L01_CE_2; }
}

void TX_Mode(uint8_t n,uint8_t numofslave)
{
	uint8_t INIT_ADDR[5]= {0x20,0x1A,0xB1,0xB1,0x01}; // 必须与RX地址完全一致

	if (n==1) { Clr_NRF24L01_CE; }
	if (n==2) { Clr_NRF24L01_CE_2; }

	// 写TX节点地址
	NRF24L01_Write_Buf(n,SPI_WRITE_REG+TX_ADDR,(unsigned char*)INIT_ADDR,5);
	// 写RX节点地址(为了能接收到ACK应答信号，这里也必须配)
	NRF24L01_Write_Buf(n,SPI_WRITE_REG+RX_ADDR_P0,(unsigned char*)INIT_ADDR,5);
	// 使能通道0的自动应答
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+EN_AA,0x01);
	// 使能通道0的接收地址
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+EN_RXADDR,0x01);
	// 【新增】强制设置地址宽度为 5 字节
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+SETUP_AW,0x03);
	// 【关键修改】建立自动重发：1500us重发延时，最多重发10次 (给克隆芯片喘息时间)
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+SETUP_RETR,0x5A);
	// 设置RF通信频率 频道40
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+RF_CH,40);
	// 【新增】TX端也必须设置接收通道0的宽度，否则无法解调ACK信号！
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+RX_PW_P0,8);
	// 【关键修改】设置1Mbps速率
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+RF_SETUP,0x01);
	// 配置基本工作模式的参数; PWR_UP, EN_CRC, 16BIT_CRC, PRIM_TX发射模式
	NRF24L01_Write_Reg(n,SPI_WRITE_REG+CONFIG, 0x0e);
}
