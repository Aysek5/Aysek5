/*
 * can_bootloader.c
 *
 *  Created on: 27 Tem 2023
 *      Author: mfati
 */

#include "can_bootloader.h"
#include "can_message.h"
#include "bootloader_command_Id.h"
#include "stdlib.h"
#include "string.h"

/* Extern Rx Message */
extern CAN_Message_t canRxEnteryBLReq;
extern CAN_Message_t canRxGetVersionBLReq;
extern CAN_Message_t canRxGetHelpBLReq;
extern CAN_Message_t canRxGetChipIdBLReq;
extern CAN_Message_t canRxGetRDPStatusBLReq;
extern CAN_Message_t canRxGoToProgramBLReq;
extern CAN_Message_t canRxFlashEraseBLReq;
extern CAN_Message_t canRxFlashReadBLReq;
extern CAN_Message_t canRxFlashWriteBLReq;
extern CAN_Message_t canRxFlashWriteCrcandLengthBLReq;
extern CAN_Message_t canRxGetUniqueIdBLReq;
/* Extern Tx Message */
extern CAN_Message_t canTxEnteryBLRes;
extern CAN_Message_t canTxGetVersionBLRes;
extern CAN_Message_t canTxGetHelpBLRes;
extern CAN_Message_t canTxGetChipIdBLRes;
extern CAN_Message_t canTxGetRDPStatusBLRes;
extern CAN_Message_t canTxGoToProgramBLRes;
extern CAN_Message_t canTxFlashEraseBLRes;
extern CAN_Message_t canTxFlashReadInfoBLRes;
extern CAN_Message_t canTxFlashReadDataBLRes;
extern CAN_Message_t canTxFlashWriteCrcInfoBLRes;
extern CAN_Message_t canTxFlashWriteStatusBLRes;
extern CAN_Message_t canTxGetUniqueIdBLRes;

uint8_t supported_commands[] = {0x20, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28};

void Bootloader_Control(bootloader_control_t *blControl)
{
	while(1)
	{
		switch(blControl->blState)
		{

		case BL_In_Entery_State:

			if(blControl->newStateChanged && canRxEnteryBLReq.rxMessage.newMessageStatus)
			{
				blControl->newStateChanged = false;
				canRxEnteryBLReq.rxMessage.newMessageStatus = false;
				Enter_Bootloader();
			}

			break;
		case BL_In_Get_Version_State:

			if(blControl->newStateChanged && canRxGetVersionBLReq.rxMessage.newMessageStatus)
			{
				blControl->newStateChanged = false;
				canRxGetVersionBLReq.rxMessage.newMessageStatus = false;
				Bootloader_Get_Version();
			}

			break;
		case BL_In_Get_Help_State:

			if(blControl->newStateChanged && canRxGetHelpBLReq.rxMessage.newMessageStatus)
			{
				blControl->newStateChanged = false;
				canRxGetHelpBLReq.rxMessage.newMessageStatus = false;
				Bootloader_Get_Help(supported_commands);
			}

			break;
		case BL_In_Get_ChipId_State:

			if(blControl->newStateChanged && canRxGetChipIdBLReq.rxMessage.newMessageStatus)
			{
				blControl->newStateChanged = false;
				canRxGetChipIdBLReq.rxMessage.newMessageStatus = false;
				Bootloader_Get_ChipId();
			}

			break;
		case BL_In_Get_RDP_Status_State:

			if(blControl->newStateChanged && canRxGetRDPStatusBLReq.rxMessage.newMessageStatus)
			{
				blControl->newStateChanged = false;
				canRxGetRDPStatusBLReq.rxMessage.newMessageStatus = false;
				Bootlaoder_Get_RDP_Status();
			}

			break;
		case BL_In_Go_To_Program_State:

			if(blControl->newStateChanged && canRxGoToProgramBLReq.rxMessage.newMessageStatus)
			{
				blControl->newStateChanged = false;
				canRxGoToProgramBLReq.rxMessage.newMessageStatus = false;
				Bootloader_Go_To_Program();
			}

			break;
		case BL_In_Flash_Erase_State:

			if(blControl->newStateChanged && canRxFlashEraseBLReq.rxMessage.newMessageStatus)
			{
				blControl->newStateChanged = false;
				canRxFlashEraseBLReq.rxMessage.newMessageStatus = false;
				Bootloader_Erase_Flash();
			}

			break;
		case BL_In_Memory_Write_State:

			if(blControl->newStateChanged && canRxFlashWriteBLReq.rxMessage.newMessageStatus)
			{
				Bootloader_Write_Flash();
			}

			break;
		case BL_In_Memory_Read_State:

			if(blControl->newStateChanged && canRxFlashReadBLReq.rxMessage.newMessageStatus)
			{
				blControl->newStateChanged = false;
				canRxFlashReadBLReq.rxMessage.newMessageStatus = false;
				Bootlaoder_Read_Flash();
			}

			break;
		case BL_In_Get_Unique_Id_State:

			if(blControl->newStateChanged && canRxGetUniqueIdBLReq.rxMessage.newMessageStatus)
			{
				blControl->newStateChanged = false;
				canRxGetUniqueIdBLReq.rxMessage.newMessageStatus = false;
				Bootloader_Get_Unique_Id();
			}

			break;
		}
	}
}

void Enter_Bootloader(void)
{
	uint8_t txData[1] = {0};
	txData[0] = 0x01;
	canTxEnteryBLRes.txMessage.txData = txData;
	CAN_Send_Message(&canTxEnteryBLRes);
}

void Bootloader_Get_Version(void)
{
	uint8_t txData[2] = {0};
	txData[0] = 0x01;
	txData[1] = BOOTLOADER_VERSION;
	canTxGetVersionBLRes.txMessage.txData = txData;
	CAN_Send_Message(&canTxGetVersionBLRes);
}

void Bootloader_Get_Help(uint8_t* commands)
{
	uint8_t txData[8] = {0};

	memcpy(txData, commands, 8);
	canTxGetHelpBLRes.txMessage.txData = txData;
	CAN_Send_Message(&canTxGetHelpBLRes);
}

void Bootloader_Get_ChipId(void)
{
	uint8_t txData[3] = {0};

	uint16_t BL_DEVICE_ID = (uint16_t)(DBGMCU->IDCODE & 0xFFF);

	txData[0] = 0x01;
	txData[1] = (uint8_t)(BL_DEVICE_ID & 0xFF);
	txData[2] = (uint8_t)((BL_DEVICE_ID >> 8) & 0xFF);

	canTxGetChipIdBLRes.txMessage.txData = txData;
	CAN_Send_Message(&canTxGetChipIdBLRes);
}

void Bootlaoder_Get_RDP_Status(void)
{
	uint8_t txData[2] = {0};

	uint8_t BL_FLASH_RDP_LEVEL;

	FLASH_OBProgramInitTypeDef OB_InitStruct = {0};
	HAL_FLASHEx_OBGetConfig(&OB_InitStruct);
	BL_FLASH_RDP_LEVEL = (uint8_t)OB_InitStruct.RDPLevel;

	txData[0] = 0x03;
	txData[1] = BL_FLASH_RDP_LEVEL;

	canTxGetRDPStatusBLRes.txMessage.txData = txData;
	CAN_Send_Message(&canTxGetRDPStatusBLRes);
}

void Bootloader_Go_To_Program(void)
{
	uint8_t txData[1] = {0};

	void (*Bootloader_Jump_To_Program)(void);
	uint32_t addressValue = (uint32_t)*(volatile unsigned int*)(FLASH_SECTOR2_BASE_ADDRESS + 4);

	if(addressValue >= FLASH_BASE && addressValue <= FLASH_END && addressValue != 0)
	{
		Bootloader_Jump_To_Program = (void*)addressValue;
		Bootloader_Jump_To_Program();
	}
	else
	{
		// Yanlış adres seçimi
		txData[0] = 0x00;
		canTxGoToProgramBLRes.txMessage.txData = txData;
		CAN_Send_Message(&canTxGoToProgramBLRes);
	}

}

void Bootloader_Erase_Flash(void)
{
	uint8_t txData[1] = {0};

	HAL_StatusTypeDef eraseStatus = {0};
	FLASH_EraseInitTypeDef FlashEraseInitStruct = {0};
	uint32_t sectorError = 0;

	FlashEraseInitStruct.TypeErase	= FLASH_TYPEERASE_SECTORS;
	FlashEraseInitStruct.Sector 	= FLASH_SECTOR_2;
	FlashEraseInitStruct.NbSectors	= 9;

	HAL_FLASH_Unlock();
	eraseStatus = HAL_FLASHEx_Erase(&FlashEraseInitStruct, &sectorError);
	HAL_FLASH_Lock();

	if(eraseStatus == HAL_OK)
	{
		// Silme işlemi başarı ile gerçekleşti.
		txData[0] = 0x55;
		canTxFlashEraseBLRes.txMessage.txData = txData;
		CAN_Send_Message(&canTxFlashEraseBLRes);
	}
	else
	{
		// Silme işlemi başarısız.
		txData[0] = 0xAA;
		canTxFlashEraseBLRes.txMessage.txData = txData;
		CAN_Send_Message(&canTxFlashEraseBLRes);
	}
}

void Bootloader_CRC_Result_Send(bool status)
{
	uint8_t txData[1] = {0};

	if(status)
		txData[0] = 0xAA;
	else
		txData[0] = 0xBB;

	canTxFlashWriteCrcInfoBLRes.txMessage.txData = txData;
	CAN_Send_Message(&canTxFlashWriteCrcInfoBLRes);
}

void Bootloader_Write_Result_Send(bool status)
{
	uint8_t txData[1] = {0};

	if(status)
		txData[0] = 0xCC;
	else
		txData[0] = 0xDD;

	canTxFlashWriteStatusBLRes.txMessage.txData = txData;
	CAN_Send_Message(&canTxFlashWriteStatusBLRes);
}

uint8_t crcValue;
uint8_t crcCheckValue;
uint8_t dataLength;
extern uint8_t pageBuffer[256];
uint32_t flashWriteBuffer[64];
uint32_t flashWriteData;
bool eraseFlashStatus = true;
uint32_t myAddress = 0x08008000;
uint8_t writeProbCounter;
uint8_t flashWriteStatus;

uint8_t Bootloader_CRC_Check(uint8_t* frame, uint8_t length)
{
	uint8_t retWert = 0;
	uint16_t dummy = 0;

	for(int i = 0; i <= length; i++)
	{
		dummy += frame[i];

		if(dummy > 255)
			dummy -= 255;
	}

	retWert = (uint8_t)dummy;
	retWert ^= 0xFF;

	return retWert;
}

HAL_StatusTypeDef Bootloader_Flash_Memory_Write(uint32_t *pBuffer, uint32_t len)
{
	HAL_StatusTypeDef writeStatus;

	HAL_FLASH_Unlock();

	for(int i = 0; i < len; i++)
	{
		writeStatus = HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, myAddress, pBuffer[i]);
		myAddress += 4;

		if(writeStatus != HAL_OK)
		{
			writeProbCounter++;
			//myAddress = 0x08008000;
			//return false;
		}
	}

	HAL_FLASH_Lock();

	return true;
}

void Bootloader_Write_Flash(void)
{
	// 1 - Tüm dataları al
	if(canRxFlashWriteCrcandLengthBLReq.rxMessage.newMessageStatus)
	{
		// Yeni paket geldi. . .
		canRxFlashWriteCrcandLengthBLReq.rxMessage.newMessageStatus = false;
		crcValue = canRxFlashWriteCrcandLengthBLReq.rxMessage.rxData[0]; // bu deger host tarafından gönderıldı.
		dataLength = canRxFlashWriteCrcandLengthBLReq.rxMessage.rxData[1]; // bu deger host tarafından gonderıldı

		// 2 - CRC Hesapla
		crcCheckValue = Bootloader_CRC_Check(pageBuffer, dataLength);

		// 3 - CRC Sonuç Bilgisi Dön
		if(crcValue == crcCheckValue)
		{
			Bootloader_CRC_Result_Send(true);

			// 4 - Flash'a yazılacak verileri toplarla

			for(int i = 0; i <= dataLength + 1; i++)
			{
				if((i != 0) && (i % 4 == 0))
				{
					flashWriteBuffer[i / 4 - 1] = flashWriteData;
					flashWriteData = 0;
				}

				if(i % 4 == 0)
					flashWriteData = pageBuffer[i];
				if(i % 4 == 1)
					flashWriteData |= pageBuffer[i] << 8;
				if(i % 4 == 2)
					flashWriteData |= pageBuffer[i] << 16;
				if(i % 4 == 3)
					flashWriteData |= pageBuffer[i] << 24;
			}

			for(int i = 0; i < dataLength; i++)
				pageBuffer[i] = 0;

			// Flash' ı Tmeizle
			if(eraseFlashStatus)
			{
				eraseFlashStatus = false;

				Bootloader_Erase_Flash();
			}

			// 5 - Flash'a yaz
			flashWriteStatus = Bootloader_Flash_Memory_Write(flashWriteBuffer, 64);

			// 6 - Flash'a yazma durumunu gönder
			Bootloader_Write_Result_Send(flashWriteStatus);
		}
		else
		{
			Bootloader_CRC_Result_Send(false);
			Bootloader_Write_Result_Send(false);
			myAddress = 0x08008000;
		}
	}
}

uint32_t Bootloader_Calculate_Flash_Length(void)
{
	uint32_t address = 0x08008000;
	uint32_t flashDataLength = 0;
	HAL_FLASH_Unlock();

	while(1)
	{
		if((uint32_t)*(volatile unsigned int*)address != 0xFFFFFFFF)
		{
			flashDataLength += 1;
			address += 4;
		}
		else
			break;
	}

	HAL_FLASH_Lock();

	return flashDataLength;
}

void Bootlaoder_Read_Flash_Data_And_Send(uint32_t maxReadLength, uint32_t startAddress)
{
	uint8_t txData[5];

	HAL_FLASH_Unlock();

	for(int i = 0; i <= maxReadLength; i++)
	{
		if((uint32_t)*(volatile unsigned int*)startAddress == 0xFFFFFFFF)
			break;

		txData[0] = 1;
		txData[1] = (uint32_t)*(volatile unsigned int*)startAddress & 0xFF;
		txData[2] = ((uint32_t)*(volatile unsigned int*)startAddress >> 8) & 0xFF;
		txData[3] = ((uint32_t)*(volatile unsigned int*)startAddress >> 16) & 0xFF;
		txData[4] = ((uint32_t)*(volatile unsigned int*)startAddress >> 24) & 0xFF;

		startAddress += 4;

		canTxFlashReadDataBLRes.txMessage.txData = txData;
		CAN_Send_Message(&canTxFlashReadDataBLRes);
		HAL_Delay(1);
	}

	HAL_FLASH_Lock();
}

void Bootlaoder_Read_Flash(void)
{
	uint8_t txData[5];

	uint32_t flashLenght = Bootloader_Calculate_Flash_Length();

	uint8_t BL_FLASH_LENGTH_LSB1 = (flashLenght & 0xFF);			// 0 - 8
	uint8_t BL_FLASH_LENGTH_LSB2 = ((flashLenght >> 8) & 0xFF);		// 8 - 16
	uint8_t BL_FLASH_LENGTH_MSB1 = ((flashLenght >> 16) & 0xFF);	// 16 - 24
	uint8_t BL_FLASH_LENGTH_MSB2 = ((flashLenght >> 24) & 0xFF);	// 24 - 32

	txData[0] = 0x11;
	txData[1] = BL_FLASH_LENGTH_LSB1;
	txData[2] = BL_FLASH_LENGTH_LSB2;
	txData[3] = BL_FLASH_LENGTH_MSB1;
	txData[4] = BL_FLASH_LENGTH_MSB2;

	canTxFlashReadInfoBLRes.txMessage.txData = txData;
	CAN_Send_Message(&canTxFlashReadInfoBLRes);

	Bootlaoder_Read_Flash_Data_And_Send(flashLenght, 0x08008000);

	txData[0] = 0x22;
	txData[1] = 0;
	txData[2] = 0;
	txData[3] = 0;
	txData[4] = 0;

	canTxFlashReadInfoBLRes.txMessage.txData = txData;
	CAN_Send_Message(&canTxFlashReadInfoBLRes);
}

uint32_t uniqueId1, uniqueId2, uniqueId3;

void Bootloader_Get_Unique_Id(void)
{
	uint8_t txData[5];

	uniqueId1 = (uint32_t)*(volatile unsigned int*)UID_BASE;		// 0 - 31

	txData[0] = 0x01;
	txData[1] = uniqueId1 & 0xFF;			// LSB1
	txData[2] = (uniqueId1 >> 8) & 0xFF;	// LSB2
	txData[3] = (uniqueId1 >> 16) & 0xFF;	// MSB1
	txData[4] = (uniqueId1 >> 24) & 0xFF;	// MSB2

	canTxGetUniqueIdBLRes.txMessage.txData = txData;
	CAN_Send_Message(&canTxGetUniqueIdBLRes);
	HAL_Delay(50);

	uniqueId2 = (uint32_t)*(volatile unsigned int*)(UID_BASE + 0x04);	// 32 - 63

	txData[0] = 0x02;
	txData[1] = uniqueId2 & 0xFF;			// LSB1
	txData[2] = (uniqueId2 >> 8) & 0xFF;	// LSB2
	txData[3] = (uniqueId2 >> 16) & 0xFF;	// MSB1
	txData[4] = (uniqueId2 >> 24) & 0xFF;	// MSB2

	canTxGetUniqueIdBLRes.txMessage.txData = txData;
	CAN_Send_Message(&canTxGetUniqueIdBLRes);
	HAL_Delay(50);

	uniqueId3 = (uint32_t)*(volatile unsigned int*)(UID_BASE + 0x08);	// 64 - 95

	txData[0] = 0x03;
	txData[1] = uniqueId3 & 0xFF;			// LSB1
	txData[2] = (uniqueId3 >> 8) & 0xFF;	// LSB2
	txData[3] = (uniqueId3 >> 16) & 0xFF;	// MSB1
	txData[4] = (uniqueId3 >> 24) & 0xFF;	// MSB2

	canTxGetUniqueIdBLRes.txMessage.txData = txData;
	CAN_Send_Message(&canTxGetUniqueIdBLRes);
	HAL_Delay(50);
}

bool Check_Enter_Bootloader_Command(void)
{
	// 5 sn boyunca Enter bootloader komutunun gelip gelmediğini kontrol et
	uint32_t currentTick = HAL_GetTick();

	do
	{
		if(canRxEnteryBLReq.rxMessage.newMessageStatus == Received)
			if(canRxEnteryBLReq.rxMessage.rxHeader->StdId == CAN_BL_ENTERY_REQUEST_ID)
				if(canRxEnteryBLReq.rxMessage.rxData[0] == 0x01)
					return true;
	}
	while(abs(HAL_GetTick() - currentTick) <= 5000);

	// Eğer komut gelirse true döndür		-> return true
	// Eğer komut gelmezse false döndür		-> return false

	return false;
}

void Jump_To_User_Application(void)
{
	// 1- Kullanıcı uygulamasının sıfırlama işlevinin adresini tutan bir fonksiyon göstericisi
	void (*can_bootloader_user_app_reset_handler)(void);
	// 2- MSP (Main Stack Pointer) değerini al
	uint32_t mspValue = *(volatile uint32_t*)FLASH_SECTOR2_BASE_ADDRESS;
	__set_MSP(mspValue);
	// 3- Sıfırlama işleyicisinin değerini al
	uint32_t resetValue = *(volatile uint32_t*)(FLASH_SECTOR2_BASE_ADDRESS + 4);
	// 4- Sıfırlama işleyicisi ile bir işlev başlat
	can_bootloader_user_app_reset_handler = (void*) resetValue;
	// Sıfırlama işleyicisini çağır ve kullanıcı uygulamasına atla
	can_bootloader_user_app_reset_handler();
}
