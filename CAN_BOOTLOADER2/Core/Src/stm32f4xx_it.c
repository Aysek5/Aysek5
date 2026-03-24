/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f4xx_it.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f4xx_it.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "can_ex.h"
#include "can_message.h"
#include "can_bootloader.h"
#include "bootloader_command_Id.h"
#include "string.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

CAN_RxHeaderTypeDef rxHeader1;
uint8_t rxData1[8] = {0};
uint8_t canRxEntery[8] = {0};
uint8_t canRxGetVersion[8] = {0};
uint8_t canRxGetHelp[8] = {0};
uint8_t canRxGetChipId[8] = {0};
uint8_t canRxGetRDPStatus[8] = {0};
uint8_t canRxGoToProgram[8] = {0};
uint8_t canRxFlashErase[8] = {0};
uint8_t canRxFlashRead[8] = {0};
uint8_t canRxFlashWrite[8] = {0};
uint8_t canRxFlashWriteCrcandLength[8] = {0};
uint8_t canRxGetUniqueId[8] = {0};

uint8_t pageBuffer[256];
uint16_t pageBufferIndex;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/
extern CAN_HandleTypeDef hcan1;
extern UART_HandleTypeDef huart2;
/* USER CODE BEGIN EV */
extern bootloader_control_t bootloaderControl;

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
/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M4 Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
  /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

  /* USER CODE END NonMaskableInt_IRQn 0 */
  /* USER CODE BEGIN NonMaskableInt_IRQn 1 */
  while (1)
  {
  }
  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  /* USER CODE BEGIN HardFault_IRQn 0 */

  /* USER CODE END HardFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_HardFault_IRQn 0 */
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
}

/**
  * @brief This function handles Memory management fault.
  */
void MemManage_Handler(void)
{
  /* USER CODE BEGIN MemoryManagement_IRQn 0 */

  /* USER CODE END MemoryManagement_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_MemoryManagement_IRQn 0 */
    /* USER CODE END W1_MemoryManagement_IRQn 0 */
  }
}

/**
  * @brief This function handles Pre-fetch fault, memory access fault.
  */
void BusFault_Handler(void)
{
  /* USER CODE BEGIN BusFault_IRQn 0 */

  /* USER CODE END BusFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_BusFault_IRQn 0 */
    /* USER CODE END W1_BusFault_IRQn 0 */
  }
}

/**
  * @brief This function handles Undefined instruction or illegal state.
  */
void UsageFault_Handler(void)
{
  /* USER CODE BEGIN UsageFault_IRQn 0 */

  /* USER CODE END UsageFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_UsageFault_IRQn 0 */
    /* USER CODE END W1_UsageFault_IRQn 0 */
  }
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
  /* USER CODE BEGIN SVCall_IRQn 0 */

  /* USER CODE END SVCall_IRQn 0 */
  /* USER CODE BEGIN SVCall_IRQn 1 */

  /* USER CODE END SVCall_IRQn 1 */
}

/**
  * @brief This function handles Debug monitor.
  */
void DebugMon_Handler(void)
{
  /* USER CODE BEGIN DebugMonitor_IRQn 0 */

  /* USER CODE END DebugMonitor_IRQn 0 */
  /* USER CODE BEGIN DebugMonitor_IRQn 1 */

  /* USER CODE END DebugMonitor_IRQn 1 */
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
  /* USER CODE BEGIN PendSV_IRQn 0 */

  /* USER CODE END PendSV_IRQn 0 */
  /* USER CODE BEGIN PendSV_IRQn 1 */

  /* USER CODE END PendSV_IRQn 1 */
}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */

  /* USER CODE END SysTick_IRQn 0 */
  HAL_IncTick();
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32F4xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f4xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles CAN1 RX0 interrupts.
  */
void CAN1_RX0_IRQHandler(void)
{
  /* USER CODE BEGIN CAN1_RX0_IRQn 0 */

	if(HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &rxHeader1, rxData1) == HAL_OK)
	{
		/*
		 * Mesaj Alındı...
		 */
		switch(rxHeader1.StdId)
		{
		case CAN_BL_ENTERY_REQUEST_ID:

			// Enter Bootloader Command

			memcpy(canRxEntery, rxData1, 1);
			canRxEnteryBLReq.rxMessage.rxHeader = &rxHeader1;
			canRxEnteryBLReq.rxMessage.rxData   = canRxEntery;
			canRxEnteryBLReq.rxMessage.newMessageStatus = Received;
			memset(rxData1, 0, 8);

			bootloaderControl.blState = BL_In_Entery_State;
			bootloaderControl.newStateChanged = true;

			break;

		case CAN_BL_GET_VERSION_ID:

			memcpy(canRxGetVersion, rxData1, 1);

			if(canRxGetVersion[0] == 0xA0)
			{
				canRxGetVersionBLReq.rxMessage.rxHeader = &rxHeader1;
				canRxGetVersionBLReq.rxMessage.rxData   = canRxGetVersion;
				canRxGetVersionBLReq.rxMessage.newMessageStatus = Received;

				bootloaderControl.blState = BL_In_Get_Version_State;
				bootloaderControl.newStateChanged = true;
			}
			memset(rxData1, 0, 8);

			break;

		case CAN_BL_GET_HELP_ID:

			memcpy(canRxGetHelp, rxData1, 1);
			if(canRxGetHelp[0] == 0xA1)
			{
				canRxGetHelpBLReq.rxMessage.rxHeader = &rxHeader1;
				canRxGetHelpBLReq.rxMessage.rxData   = canRxGetHelp;
				canRxGetHelpBLReq.rxMessage.newMessageStatus = Received;

				bootloaderControl.blState = BL_In_Get_Help_State;
				bootloaderControl.newStateChanged = true;
			}

			memset(rxData1, 0, 8);
			break;

		case CAN_BL_GET_CID_ID:

			memcpy(canRxGetChipId, rxData1, 1);
			if(canRxGetChipId[0] == 0xA2)
			{
				canRxGetChipIdBLReq.rxMessage.rxHeader = &rxHeader1;
				canRxGetChipIdBLReq.rxMessage.rxData   = canRxGetChipId;
				canRxGetChipIdBLReq.rxMessage.newMessageStatus = Received;

				bootloaderControl.blState = BL_In_Get_ChipId_State;
				bootloaderControl.newStateChanged = true;
			}
			memset(rxData1, 0, 8);
			break;

		case CAN_BL_GET_RDP_STATUS_ID:

			memcpy(canRxGetRDPStatus, rxData1, 1);
			if(canRxGetRDPStatus[0] == 0xA3)
			{
				canRxGetRDPStatusBLReq.rxMessage.rxHeader = &rxHeader1;
				canRxGetRDPStatusBLReq.rxMessage.rxData   = canRxGetRDPStatus;
				canRxGetRDPStatusBLReq.rxMessage.newMessageStatus = Received;

				bootloaderControl.blState = BL_In_Get_RDP_Status_State;
				bootloaderControl.newStateChanged = true;
			}
			memset(rxData1, 0, 8);
			break;

		case CAN_BL_GO_TO_PROGRAM_ID:

			memcpy(canRxGoToProgram, rxData1, 1);
			if(canRxGoToProgram[0] == 0xA4)
			{
				canRxGoToProgramBLReq.rxMessage.rxHeader 	= &rxHeader1;
				canRxGoToProgramBLReq.rxMessage.rxData 		= canRxGoToProgram;
				canRxGoToProgramBLReq.rxMessage.newMessageStatus = Received;

				bootloaderControl.blState = BL_In_Go_To_Program_State;
				bootloaderControl.newStateChanged = true;
			}
			memset(rxData1, 0, 8);
			break;

		case CAN_BL_FLASH_ERASE_ID:

			memcpy(canRxFlashErase, rxData1, 1);
			if(canRxFlashErase[0] == 0xA5)
			{
				canRxFlashEraseBLReq.rxMessage.rxHeader 	= &rxHeader1;
				canRxFlashEraseBLReq.rxMessage.rxData		= canRxFlashErase;
				canRxFlashEraseBLReq.rxMessage.newMessageStatus = Received;

				bootloaderControl.blState = BL_In_Flash_Erase_State;
				bootloaderControl.newStateChanged = true;
			}
			memset(rxData1, 0, 8);
			break;

		case CAN_BL_MEM_READ_ID:

			memcpy(canRxFlashRead, rxData1, 1);
			if(canRxFlashRead[0] == 0xA7)
			{
				canRxFlashReadBLReq.rxMessage.rxHeader 		= &rxHeader1;
				canRxFlashReadBLReq.rxMessage.rxData		= canRxFlashRead;
				canRxFlashReadBLReq.rxMessage.newMessageStatus = Received;

				bootloaderControl.blState = BL_In_Memory_Read_State;
				bootloaderControl.newStateChanged = true;
			}
			memset(rxData1, 0, 8);
			break;


		case CAN_BL_MEM_WRITE_ID:

			memcpy(canRxFlashWrite, rxData1, 8);

			memcpy(&pageBuffer[pageBufferIndex], rxData1, rxHeader1.DLC);
			pageBufferIndex += rxHeader1.DLC;

			if(pageBufferIndex >= 256)
				pageBufferIndex = 0;

			canRxFlashWriteBLReq.rxMessage.rxHeader = &rxHeader1;
			canRxFlashWriteBLReq.rxMessage.rxData = canRxFlashWrite;
			canRxFlashWriteBLReq.rxMessage.newMessageStatus = Received;

			memset(rxData1, 0, 8);

			if(bootloaderControl.blState != BL_In_Memory_Write_State)
			{
				bootloaderControl.blState = BL_In_Memory_Write_State;
				bootloaderControl.newStateChanged = true;
			}

			break;

		case CAN_BL_MEM_WRITE_CRC_LENGTH_ID:

			memcpy(canRxFlashWriteCrcandLength, rxData1, 2);

			canRxFlashWriteCrcandLengthBLReq.rxMessage.rxHeader = &rxHeader1;
			canRxFlashWriteCrcandLengthBLReq.rxMessage.rxData = canRxFlashWriteCrcandLength;
			canRxFlashWriteCrcandLengthBLReq.rxMessage.newMessageStatus = Received;

			memset(rxData1, 0, 8);

			break;

		case CAN_BL_GET_UNIQUE_ID:

			memcpy(canRxGetUniqueId, rxData1, 1);

			if(canRxGetUniqueId[0] == 0xA8)
			{
				canRxGetUniqueIdBLReq.rxMessage.rxHeader = &rxHeader1;
				canRxGetUniqueIdBLReq.rxMessage.rxData   = canRxGetUniqueId;
				canRxGetUniqueIdBLReq.rxMessage.newMessageStatus = Received;
			}

			bootloaderControl.blState = BL_In_Get_Unique_Id_State;
			bootloaderControl.newStateChanged = true;

			memset(rxData1, 0, 8);
		}
	}

  /* USER CODE END CAN1_RX0_IRQn 0 */
  HAL_CAN_IRQHandler(&hcan1);
  /* USER CODE BEGIN CAN1_RX0_IRQn 1 */

  /* USER CODE END CAN1_RX0_IRQn 1 */
}

/**
  * @brief This function handles USART2 global interrupt.
  */
void USART2_IRQHandler(void)
{
  /* USER CODE BEGIN USART2_IRQn 0 */

  /* USER CODE END USART2_IRQn 0 */
  HAL_UART_IRQHandler(&huart2);
  /* USER CODE BEGIN USART2_IRQn 1 */

  /* USER CODE END USART2_IRQn 1 */
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
