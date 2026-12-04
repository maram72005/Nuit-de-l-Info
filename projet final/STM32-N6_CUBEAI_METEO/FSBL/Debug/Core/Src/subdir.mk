################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Core/Src/hcsr04.c \
../Core/Src/iks4a1_sensors.c \
../Core/Src/lora_app.c \
../Core/Src/main.c \
../Core/Src/soy_luna_model.c \
../Core/Src/stm32n6xx_hal_i2c.c \
../Core/Src/stm32n6xx_hal_i2c_ex.c \
../Core/Src/stm32n6xx_hal_msp.c \
../Core/Src/stm32n6xx_hal_timebase_tim.c \
../Core/Src/stm32n6xx_it.c \
../Core/Src/syscalls.c \
../Core/Src/sysmem.c \
../Core/Src/system_stm32n6xx_fsbl.c 

OBJS += \
./Core/Src/hcsr04.o \
./Core/Src/iks4a1_sensors.o \
./Core/Src/lora_app.o \
./Core/Src/main.o \
./Core/Src/soy_luna_model.o \
./Core/Src/stm32n6xx_hal_i2c.o \
./Core/Src/stm32n6xx_hal_i2c_ex.o \
./Core/Src/stm32n6xx_hal_msp.o \
./Core/Src/stm32n6xx_hal_timebase_tim.o \
./Core/Src/stm32n6xx_it.o \
./Core/Src/syscalls.o \
./Core/Src/sysmem.o \
./Core/Src/system_stm32n6xx_fsbl.o 

C_DEPS += \
./Core/Src/hcsr04.d \
./Core/Src/iks4a1_sensors.d \
./Core/Src/lora_app.d \
./Core/Src/main.d \
./Core/Src/soy_luna_model.d \
./Core/Src/stm32n6xx_hal_i2c.d \
./Core/Src/stm32n6xx_hal_i2c_ex.d \
./Core/Src/stm32n6xx_hal_msp.d \
./Core/Src/stm32n6xx_hal_timebase_tim.d \
./Core/Src/stm32n6xx_it.d \
./Core/Src/syscalls.d \
./Core/Src/sysmem.d \
./Core/Src/system_stm32n6xx_fsbl.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/%.o Core/Src/%.su Core/Src/%.cyclo: ../Core/Src/%.c Core/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m55 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32N657xx -DUSE_NUCLEO_64 -c -I../Core/Inc -I../X-CUBE-AI/App -I../../Middlewares/ST/AI/Inc -I../../Drivers/STM32N6xx_HAL_Driver/Inc -I../../Drivers/CMSIS/Device/ST/STM32N6xx/Include -I../../Drivers/STM32N6xx_HAL_Driver/Inc/Legacy -I../../Drivers/CMSIS/Include -I../../Drivers/BSP/STM32N6xx_Nucleo -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -mcmse -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Core-2f-Src

clean-Core-2f-Src:
	-$(RM) ./Core/Src/hcsr04.cyclo ./Core/Src/hcsr04.d ./Core/Src/hcsr04.o ./Core/Src/hcsr04.su ./Core/Src/iks4a1_sensors.cyclo ./Core/Src/iks4a1_sensors.d ./Core/Src/iks4a1_sensors.o ./Core/Src/iks4a1_sensors.su ./Core/Src/lora_app.cyclo ./Core/Src/lora_app.d ./Core/Src/lora_app.o ./Core/Src/lora_app.su ./Core/Src/main.cyclo ./Core/Src/main.d ./Core/Src/main.o ./Core/Src/main.su ./Core/Src/soy_luna_model.cyclo ./Core/Src/soy_luna_model.d ./Core/Src/soy_luna_model.o ./Core/Src/soy_luna_model.su ./Core/Src/stm32n6xx_hal_i2c.cyclo ./Core/Src/stm32n6xx_hal_i2c.d ./Core/Src/stm32n6xx_hal_i2c.o ./Core/Src/stm32n6xx_hal_i2c.su ./Core/Src/stm32n6xx_hal_i2c_ex.cyclo ./Core/Src/stm32n6xx_hal_i2c_ex.d ./Core/Src/stm32n6xx_hal_i2c_ex.o ./Core/Src/stm32n6xx_hal_i2c_ex.su ./Core/Src/stm32n6xx_hal_msp.cyclo ./Core/Src/stm32n6xx_hal_msp.d ./Core/Src/stm32n6xx_hal_msp.o ./Core/Src/stm32n6xx_hal_msp.su ./Core/Src/stm32n6xx_hal_timebase_tim.cyclo ./Core/Src/stm32n6xx_hal_timebase_tim.d ./Core/Src/stm32n6xx_hal_timebase_tim.o ./Core/Src/stm32n6xx_hal_timebase_tim.su ./Core/Src/stm32n6xx_it.cyclo ./Core/Src/stm32n6xx_it.d ./Core/Src/stm32n6xx_it.o ./Core/Src/stm32n6xx_it.su ./Core/Src/syscalls.cyclo ./Core/Src/syscalls.d ./Core/Src/syscalls.o ./Core/Src/syscalls.su ./Core/Src/sysmem.cyclo ./Core/Src/sysmem.d ./Core/Src/sysmem.o ./Core/Src/sysmem.su ./Core/Src/system_stm32n6xx_fsbl.cyclo ./Core/Src/system_stm32n6xx_fsbl.d ./Core/Src/system_stm32n6xx_fsbl.o ./Core/Src/system_stm32n6xx_fsbl.su

.PHONY: clean-Core-2f-Src

