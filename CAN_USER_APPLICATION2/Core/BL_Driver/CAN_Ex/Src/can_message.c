/*
 * can_message.c
 *
 *  Created on: 29 Tem 2023
 *      Author: mfati
 */

#include "can_message.h"

extern CAN_HandleTypeDef hcan1;

/*************** Rx Messages *************/
CAN_Message_t canRxEnteryBLReq;
CAN_Message_t canRxGetVersionBLReq;
CAN_Message_t canRxGetHelpBLReq;
CAN_Message_t canRxGetChipIdBLReq;
CAN_Message_t canRxGetRDPStatusBLReq;
CAN_Message_t canRxGoToProgramBLReq;
CAN_Message_t canRxFlashEraseBLReq;
CAN_Message_t canRxFlashReadBLReq;
CAN_Message_t canRxFlashWriteBLReq;
CAN_Message_t canRxFlashWriteCrcandLengthBLReq;
CAN_Message_t canRxGetUniqueIdBLReq;
CAN_Message_t canRxDenem_Fonksiyonu;
/*---------------------------------------*/

/*************** Tx Messages *************/
CAN_Message_t canTxEnteryBLRes;
uint32_t 	  enteryBLResTxMailBox;

CAN_Message_t canTxGetVersionBLRes;
uint32_t 	  getVersionBLResTxMailBox;

CAN_Message_t canTxGetHelpBLRes;
uint32_t 	  getHelpBLResTxMailBox;

CAN_Message_t canTxGetChipIdBLRes;
uint32_t 	  getChipIdBLResTxMailBox;

CAN_Message_t canTxGetRDPStatusBLRes;
uint32_t 	  getRDPStatusBLResTxMailBox;

CAN_Message_t canTxGoToProgramBLRes;
uint32_t 	  goToProgramBLResTxMailBox;

CAN_Message_t canTxFlashEraseBLRes;
uint32_t 	  flashEraseBLResTxMailBox;

CAN_Message_t canTxFlashReadInfoBLRes;
uint32_t 	  flashReadInfoBLResTxMailBox;

CAN_Message_t canTxFlashReadDataBLRes;
uint32_t 	  flashReadDataBLResTxMailBox;

CAN_Message_t canTxFlashWriteCrcInfoBLRes;
uint32_t 	  flashWriteCrcInfoBLResTxMailBox;

CAN_Message_t canTxFlashWriteStatusBLRes;
uint32_t 	  flashWriteStatusBLResTxMailBox;

CAN_Message_t canTxGetUniqueIdBLRes;
uint32_t 	  getUniqueIdBLResTxMailBox;
/*---------------------------------------*/


void CAN_All_Messages_Init(void)
{
	CAN_Rx_Messages_Init();
	CAN_Tx_Messages_Init();
}

void CAN_Rx_Messages_Init(void)
{
	CAN_Rx_Message_Initialization(&canRxEnteryBLReq, 					&hcan1, CAN_RX_FIFO0);
	CAN_Rx_Message_Initialization(&canRxGetVersionBLReq, 				&hcan1, CAN_RX_FIFO0);
	CAN_Rx_Message_Initialization(&canRxGetHelpBLReq, 					&hcan1, CAN_RX_FIFO0);
	CAN_Rx_Message_Initialization(&canRxGetChipIdBLReq, 				&hcan1, CAN_RX_FIFO0);
	CAN_Rx_Message_Initialization(&canRxGetRDPStatusBLReq, 				&hcan1, CAN_RX_FIFO0);
	CAN_Rx_Message_Initialization(&canRxGoToProgramBLReq, 				&hcan1, CAN_RX_FIFO0);
	CAN_Rx_Message_Initialization(&canRxFlashEraseBLReq, 				&hcan1, CAN_RX_FIFO0);
	CAN_Rx_Message_Initialization(&canRxFlashReadBLReq, 				&hcan1, CAN_RX_FIFO0);
	CAN_Rx_Message_Initialization(&canRxFlashWriteBLReq, 				&hcan1, CAN_RX_FIFO0);
	CAN_Rx_Message_Initialization(&canRxFlashWriteCrcandLengthBLReq, 	&hcan1, CAN_RX_FIFO0);
	CAN_Rx_Message_Initialization(&canRxGetUniqueIdBLReq, 				&hcan1, CAN_RX_FIFO0);
	CAN_Rx_Message_Initialization(&canRxDenem_Fonksiyonu, &hcan1, CAN_RX_FIFO0);
}

void CAN_Tx_Messages_Init(void)
{
	CAN_Tx_Message_Initialization(&canTxEnteryBLRes, 			&hcan1, ID_ENTERY_BL_RES, 				1, &enteryBLResTxMailBox);
	CAN_Tx_Message_Initialization(&canTxGetVersionBLRes, 		&hcan1, ID_GET_VERSION_BL_RES, 			2, &getVersionBLResTxMailBox);
	CAN_Tx_Message_Initialization(&canTxGetHelpBLRes, 			&hcan1, ID_GET_HELP_BL_RES,	 			8, &getHelpBLResTxMailBox);
	CAN_Tx_Message_Initialization(&canTxGetChipIdBLRes, 		&hcan1, ID_GET_CHIP_ID_BL_RES, 			3, &getChipIdBLResTxMailBox);
	CAN_Tx_Message_Initialization(&canTxGetRDPStatusBLRes, 		&hcan1, ID_GET_RDP_STATUS_BL_RES, 		2, &getRDPStatusBLResTxMailBox);
	CAN_Tx_Message_Initialization(&canTxGoToProgramBLRes, 		&hcan1, ID_GO_TO_PROGRAM_BL_RES, 		1, &goToProgramBLResTxMailBox);
	CAN_Tx_Message_Initialization(&canTxFlashEraseBLRes, 		&hcan1, ID_FLASH_ERASE_BL_RES, 			1, &flashEraseBLResTxMailBox);
	CAN_Tx_Message_Initialization(&canTxFlashReadInfoBLRes, 	&hcan1, ID_FLASH_READ_INFO_BL_RES, 		5, &flashReadInfoBLResTxMailBox);
	CAN_Tx_Message_Initialization(&canTxFlashReadDataBLRes, 	&hcan1, ID_FLASH_READ_DATA_BL_RES, 		5, &flashReadDataBLResTxMailBox);
	CAN_Tx_Message_Initialization(&canTxFlashWriteCrcInfoBLRes, &hcan1, ID_FLASH_WRITE_CRC_INFO_BL_RES, 1, &flashWriteCrcInfoBLResTxMailBox); // burada CAN_Messsage_t türündeki structı ID_FLASH_WRITE_CRC_INFO_BL_RES bu ıd ye atamış olduk.
	CAN_Tx_Message_Initialization(&canTxFlashWriteStatusBLRes, 	&hcan1, ID_FLASH_WRITE_STATUS_BL_RES, 	1, &flashWriteStatusBLResTxMailBox);
	CAN_Tx_Message_Initialization(&canTxGetUniqueIdBLRes, 		&hcan1, ID_GET_UNIQEU_ID_BL_RES, 		5, &getUniqueIdBLResTxMailBox);
}
