/*
 * can_bootloader.h
 *
 *  Created on: 27 Tem 2023
 *      Author: mfati
 */

#ifndef BL_DRIVER_BOOTLOADER_INC_CAN_BOOTLOADER_H_
#define BL_DRIVER_BOOTLOADER_INC_CAN_BOOTLOADER_H_

#include "main.h"
#include "stdbool.h"

#define FLASH_SECTOR2_BASE_ADDRESS	0x08008000

#define BOOTLOADER_VERSION			0x01

typedef enum
{
	BL_In_Entery_State = 0,
	BL_In_Get_Version_State,
	BL_In_Get_Help_State,
	BL_In_Get_ChipId_State,
	BL_In_Get_RDP_Status_State,
	BL_In_Go_To_Program_State,
	BL_In_Flash_Erase_State,
	BL_In_Memory_Write_State,
	BL_In_Memory_Read_State,
	BL_In_Get_Unique_Id_State
}BL_Command_State;

typedef struct
{
	BL_Command_State blState;
	bool			 newStateChanged;
}bootloader_control_t;

void Bootloader_Control(bootloader_control_t *blControl);
bool Check_Enter_Bootloader_Command(void);

void Enter_Bootloader(void);
void Bootloader_Get_Version(void);
void Bootloader_Get_Help(uint8_t* commands);
void Bootloader_Get_ChipId(void);
void Bootlaoder_Get_RDP_Status(void);
void Bootloader_Go_To_Program(void);
void Bootloader_Erase_Flash(void);
void Bootloader_Write_Flash(void);
void Bootlaoder_Read_Flash(void);
void Bootloader_Get_Unique_Id(void);

void Jump_To_User_Application(void);

#endif /* BL_DRIVER_BOOTLOADER_INC_CAN_BOOTLOADER_H_ */
