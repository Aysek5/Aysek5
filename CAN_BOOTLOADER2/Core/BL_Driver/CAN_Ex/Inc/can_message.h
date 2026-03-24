/*
 * can_message.h
 *
 *  Created on: 29 Tem 2023
 *      Author: mfati
 */

#ifndef BL_DRIVER_CAN_EX_INC_CAN_MESSAGE_H_
#define BL_DRIVER_CAN_EX_INC_CAN_MESSAGE_H_

#include "can_ex.h"

#define ID_ENTERY_BL_RES				0x10
#define ID_GET_VERSION_BL_RES			0x11
#define ID_GET_HELP_BL_RES				0x12
#define ID_GET_CHIP_ID_BL_RES			0x13
#define ID_GET_RDP_STATUS_BL_RES		0x14
#define ID_GO_TO_PROGRAM_BL_RES			0x15
#define ID_FLASH_ERASE_BL_RES			0x16
#define ID_FLASH_READ_INFO_BL_RES		0x17
#define ID_FLASH_READ_DATA_BL_RES		0x18
#define ID_FLASH_WRITE_CRC_INFO_BL_RES	0x19
#define ID_FLASH_WRITE_STATUS_BL_RES	0x1A
#define ID_GET_UNIQEU_ID_BL_RES			0x1B

void CAN_All_Messages_Init(void);
void CAN_Rx_Messages_Init(void);
void CAN_Tx_Messages_Init(void);

#endif /* BL_DRIVER_CAN_EX_INC_CAN_MESSAGE_H_ */
