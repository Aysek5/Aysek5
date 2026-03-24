/*
 * can_ex.c
 *
 *  Created on: Jul 26, 2023
 *      Author: mfati
 */

#include "can_ex.h"

void CAN_Initialization(CAN_HandleTypeDef *hcan)
{
	// 1- Can başlat
	HAL_CAN_Start(hcan);
	// 2- Filtre ayarları
	CAN_Filter_Initialization(hcan);
	// 3- CAN Interrupt ayarlama
	HAL_CAN_ActivateNotification(hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
	// 4- Id ler için tanımlamalar
}

void CAN_Filter_Initialization(CAN_HandleTypeDef *hcan)
{
	CAN_FilterTypeDef sFilterConfig;

	sFilterConfig.FilterBank = 0;
	sFilterConfig.FilterFIFOAssignment = CAN_FILTER_FIFO0;
	sFilterConfig.FilterActivation = ENABLE;
	sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
	sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
	sFilterConfig.FilterIdHigh = 0x20 << 5;
	sFilterConfig.FilterIdLow = 0;
	sFilterConfig.FilterMaskIdHigh = 0x30 << 5;
	sFilterConfig.FilterMaskIdLow = 0;

	HAL_CAN_ConfigFilter(hcan, &sFilterConfig);
}

/*
  txHeader.StdId = 1;
  txHeader.DLC = 1;
  txHeader.IDE = CAN_ID_STD;
  txHeader.RTR = CAN_RTR_DATA;

  HAL_CAN_AddTxMessage(&hcan1, &txHeader, data, &txMailBox);v
 */
void CAN_Tx_Message_Initialization(CAN_Message_t *canMsg, CAN_HandleTypeDef *handle, uint32_t id, uint8_t dlc, uint32_t *txMailbox)
{
	canMsg->txMessage.canHandle 		= handle;

	canMsg->txMessage.txHeader.StdId 	= id;
	canMsg->txMessage.txHeader.DLC 		= dlc;
	canMsg->txMessage.txHeader.RTR 		= CAN_RTR_DATA;
	canMsg->txMessage.txHeader.IDE		= CAN_ID_STD;
	canMsg->txMessage.txMailBox			= txMailbox;
}

void CAN_Rx_Message_Initialization(CAN_Message_t *canMsg, CAN_HandleTypeDef *handle, uint32_t *fifoLevel)
{
	canMsg->rxMessage.canHandle 		= handle;

	canMsg->rxMessage.rxFifoLevel		= fifoLevel;
}

void CAN_Write_Bits(uint64_t *canMsgData, int startBit, int bitLen, uint64_t bits)
{
	uint64_t mask = 0;

	mask = (0xFFFFFFFFFFFFFFFF << startBit) & (0xFFFFFFFFFFFFFFFF >> (64 - (startBit + bitLen)));
	bits <<= startBit;

	*canMsgData &= ~mask;
	*canMsgData |= (mask & bits);

}

void CAN_64Bits_To_8_Bytes(uint64_t can64Bytes, uint8_t *can8Bytes, uint8_t dlc)
{
	int i = 0;
	uint8_t *ptr = (uint8_t*)&can64Bytes;

	for(i = 0; i < dlc; i++)
	{
		can8Bytes[i] = ptr[i];
	}
}

bool CAN_Send_Message(CAN_Message_t *canMsg)
{
	uint32_t currentTick = HAL_GetTick();

	do
	{
		if(HAL_GetTick() - currentTick >= 100)
			return false;
	}
	while(HAL_CAN_AddTxMessage(canMsg->txMessage.canHandle, &canMsg->txMessage.txHeader,
			canMsg->txMessage.txData, canMsg->txMessage.txMailBox) != HAL_OK);

	return true;
}

void CAN_Read_Bits(uint64_t canMsg, int startBit, int bitLen, uint64_t *dest)
{
	uint64_t mask = 0;

	mask = (0xFFFFFFFFFFFFFFFF >> (64 - bitLen));

	*dest = (canMsg >> startBit) & mask;
}

void CAN_8Bytes_To_64Bits(uint8_t *canBuff, uint64_t *can64Bit)
{
	*can64Bit = (((uint64_t)canBuff[7] << 56) |
				((uint64_t)canBuff[6] << 48)  |
				((uint64_t)canBuff[5] << 40)  |
				((uint64_t)canBuff[4] << 32)  |
				((uint64_t)canBuff[3] << 24)  |
				((uint64_t)canBuff[2] << 16)  |
				((uint64_t)canBuff[1] << 8)   |
				((uint64_t)canBuff[0] << 0));


}

bool CAN_Receive_Message(CAN_Message_t *canMsg)
{
	if(canMsg->rxMessage.newMessageStatus == Received)
	{
		canMsg->rxMessage.newMessageStatus = Not_Receive;

		switch(canMsg->rxMessage.rxHeader->StdId)
		{
		case 20:

			break;

		case 21:

			break;
		}
	}
}


