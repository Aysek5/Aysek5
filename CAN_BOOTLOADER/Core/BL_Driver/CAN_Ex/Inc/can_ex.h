/*
 * can_ex.h
 *
 *  Created on: Jul 26, 2023
 *      Author: mfati
 */

#ifndef BL_DRIVER_CAN_EX_INC_CAN_EX_H_
#define BL_DRIVER_CAN_EX_INC_CAN_EX_H_

#include "main.h"
#include "stdbool.h"

typedef enum
{
	Not_Receive = 0,
	Received	= 1
}CAN_Message_Receive_Status;

typedef struct
{
	CAN_HandleTypeDef 	*canHandle;
	CAN_TxHeaderTypeDef	txHeader;
	uint8_t				*txData;
	uint32_t			*txMailBox;
}CAN_Transit_Message_t;

typedef struct
{
	CAN_HandleTypeDef 	*canHandle;
	CAN_RxHeaderTypeDef	*rxHeader;
	uint8_t				*rxData;
	uint32_t			*rxFifoLevel;
	CAN_Message_Receive_Status newMessageStatus;
}CAN_Receive_Message_t;

typedef struct
{
	CAN_Transit_Message_t txMessage;
	CAN_Receive_Message_t rxMessage;
}CAN_Message_t;

void CAN_Initialization(CAN_HandleTypeDef *hcan);
void CAN_Filter_Initialization(CAN_HandleTypeDef *hcan);

void CAN_Tx_Message_Initialization(CAN_Message_t *canMsg, CAN_HandleTypeDef *handle, uint32_t id, uint8_t dlc, uint32_t *txMailbox);
void CAN_Rx_Message_Initialization(CAN_Message_t *canMsg, CAN_HandleTypeDef *handle, uint32_t *fifoLevel);

void CAN_Write_Bits(uint64_t *canMsgData, int startBit, int bitLen, uint64_t bits);
void CAN_64Bits_To_8_Bytes(uint64_t can64Bytes, uint8_t *can8Bytes, uint8_t dlc);
bool CAN_Send_Message(CAN_Message_t *canMsg);

void CAN_Read_Bits(uint64_t canMsg, int startBit, int bitLen, uint64_t *dest);
void CAN_8Bytes_To_64Bits(uint8_t *canBuff, uint64_t *can64Bit);
bool CAN_Receive_Message(CAN_Message_t *canMsg);

#endif /* BL_DRIVER_CAN_EX_INC_CAN_EX_H_ */
