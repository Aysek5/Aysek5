################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/BL_Driver/Bootloader/Src/can_bootloader.c 

OBJS += \
./Core/BL_Driver/Bootloader/Src/can_bootloader.o 

C_DEPS += \
./Core/BL_Driver/Bootloader/Src/can_bootloader.d 


# Each subdirectory must supply rules for building sources it contributes
Core/BL_Driver/Bootloader/Src/%.o Core/BL_Driver/Bootloader/Src/%.su Core/BL_Driver/Bootloader/Src/%.cyclo: ../Core/BL_Driver/Bootloader/Src/%.c Core/BL_Driver/Bootloader/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F407xx -c -I../Core/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc -I../Drivers/STM32F4xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F4xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/PC002/STM32CubeIDE/workspace_1.19.0/CAN_USER_APPLICATION2/Core/BL_Driver/Bootloader/Inc" -I"C:/Users/PC002/STM32CubeIDE/workspace_1.19.0/CAN_USER_APPLICATION2/Core/BL_Driver/CAN_Ex/Inc" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-BL_Driver-2f-Bootloader-2f-Src

clean-Core-2f-BL_Driver-2f-Bootloader-2f-Src:
	-$(RM) ./Core/BL_Driver/Bootloader/Src/can_bootloader.cyclo ./Core/BL_Driver/Bootloader/Src/can_bootloader.d ./Core/BL_Driver/Bootloader/Src/can_bootloader.o ./Core/BL_Driver/Bootloader/Src/can_bootloader.su

.PHONY: clean-Core-2f-BL_Driver-2f-Bootloader-2f-Src

