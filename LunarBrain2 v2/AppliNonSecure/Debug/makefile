################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Drivers/STM32N6xx_HAL_Driver/subdir.mk
-include Core/Startup/subdir.mk
-include Core/Src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := LunarBrain2_AppliNonSecure
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
LunarBrain2_AppliNonSecure.elf \

MAP_FILES += \
LunarBrain2_AppliNonSecure.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
LunarBrain2_AppliNonSecure.list \

OBJCOPY_BIN += \
LunarBrain2_AppliNonSecure.bin \


# All Target
all: main-build

# Main-build Target
main-build: LunarBrain2_AppliNonSecure.elf secondary-outputs

dependents:
	-cd C:/Users/bazme/STM32CubeIDE/workspace_2.3.0/LunarBrain2/AppliSecure/Debug && $(MAKE) clean all

# Tool invocations
LunarBrain2_AppliNonSecure.elf LunarBrain2_AppliNonSecure.map: $(OBJS) $(USER_OBJS) C:/Users/bazme/STM32CubeIDE/workspace_2.3.0/LunarBrain2/AppliSecure/Debug/LunarBrain2_AppliSecure.elf C:\Users\bazme\STM32CubeIDE\workspace_2.3.0\LunarBrain2\AppliNonSecure\STM32N657X0HXQ_LRUN.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "LunarBrain2_AppliNonSecure.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m55 -T"C:\Users\bazme\STM32CubeIDE\workspace_2.3.0\LunarBrain2\AppliNonSecure\STM32N657X0HXQ_LRUN.ld" --specs=nosys.specs -Wl,-Map="LunarBrain2_AppliNonSecure.map" -Wl,--gc-sections -static -z noexecstack --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

LunarBrain2_AppliNonSecure.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "LunarBrain2_AppliNonSecure.list"
	@echo 'Finished building: $@'
	@echo ' '

LunarBrain2_AppliNonSecure.bin: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objcopy  -O binary $(EXECUTABLES) "LunarBrain2_AppliNonSecure.bin"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) LunarBrain2_AppliNonSecure.bin LunarBrain2_AppliNonSecure.elf LunarBrain2_AppliNonSecure.list LunarBrain2_AppliNonSecure.map default.size.stdout
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST) $(OBJCOPY_BIN)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified
C:/Users/bazme/STM32CubeIDE/workspace_2.3.0/LunarBrain2/AppliSecure/Debug/LunarBrain2_AppliSecure.elf:

-include ../makefile.targets
