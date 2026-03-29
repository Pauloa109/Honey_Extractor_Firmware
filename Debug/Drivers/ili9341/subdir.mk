################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/ili9341/fonts.c \
../Drivers/ili9341/ili9341.c 

OBJS += \
./Drivers/ili9341/fonts.o \
./Drivers/ili9341/ili9341.o 

C_DEPS += \
./Drivers/ili9341/fonts.d \
./Drivers/ili9341/ili9341.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/ili9341/%.o Drivers/ili9341/%.su Drivers/ili9341/%.cyclo: ../Drivers/ili9341/%.c Drivers/ili9341/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m3 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/PC/STM32CubeIDE/workspace_1.16.0/Honey_Extractor/Drivers/ili9341" -I"D:/STM32CubeIDE/workspace_1.16.0/Honey_Extractor/Drivers/ili9341" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Drivers-2f-ili9341

clean-Drivers-2f-ili9341:
	-$(RM) ./Drivers/ili9341/fonts.cyclo ./Drivers/ili9341/fonts.d ./Drivers/ili9341/fonts.o ./Drivers/ili9341/fonts.su ./Drivers/ili9341/ili9341.cyclo ./Drivers/ili9341/ili9341.d ./Drivers/ili9341/ili9341.o ./Drivers/ili9341/ili9341.su

.PHONY: clean-Drivers-2f-ili9341

