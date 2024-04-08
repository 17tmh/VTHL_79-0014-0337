# VERSION := -10.2.1

CC      := arm-none-eabi-gcc$(VERSION)
AS      := arm-none-eabi-gcc$(VERSION) -x assembler-with-cpp
OBJCOPY := arm-none-eabi-objcopy
SIZE    := arm-none-eabi-size

BUILDFOLDER := Build

# Default value
HS2_FW_VERSION := 0

$(info HS2_FW_VERSION: $(HS2_FW_VERSION))

ifeq ($(HS2_FW_VERSION),0)
TARGET := TestProcedures
else ifeq ($(HS2_FW_VERSION),1)
TARGET := P0053_02
else ifeq ($(HS2_FW_VERSION),2)
TARGET := P0047_10
else ifeq ($(HS2_FW_VERSION),3)
TARGET := P0047_33
else ifeq ($(HS2_FW_VERSION),4)
TARGET := P0047_44
else ifeq ($(HS2_FW_VERSION),5)
TARGET := P0047_55
else ifeq ($(HS2_FW_VERSION),6)
TARGET := P0047_78
else ifeq ($(HS2_FW_VERSION),7)
TARGET := P0047_89
else ifeq ($(HS2_FW_VERSION),8)
TARGET := P0048_25
else ifeq ($(HS2_FW_VERSION),9)
TARGET := P0048_03
else ifeq ($(HS2_FW_VERSION),10)
TARGET := P0048_25_alt
else ifeq ($(HS2_FW_VERSION),11)
TARGET := P0048_03_alt
else
    $(error Unsupported HS2_FW_VERSION: $(HS2_FW_VERSION))
endif

TARGET := $(BUILDFOLDER)/Hs2A3_$(TARGET)

C_SOURCES := \
Core/Adapters/stopwatch_helper.c \
Core/Adapters/TimerInfo.c \
Core/Error.c \
Core/HS2_A3/Hs2Adc.c \
Core/HS2_A3/Hs2BoostOut.c \
Core/HS2_A3/Hs2BoostReadyIn.c \
Core/HS2_A3/Hs2DIn.c \
Core/HS2_A3/Hs2DipSwitsch.c \
Core/HS2_A3/Hs2DOut.c \
Core/HS2_A3/Hs2Rs232.c \
Core/HS2_A3/Hs2TaskHelper.c \
Core/HS2_A3/Hs2TestPins.c \
Core/main.c \
Core/P0048_xx_alt/Booster.c \
Core/P0048_xx_alt/Hs2Booster.c \
Core/P0048_xx_alt/P0048_xx_alt.c \
Core/stm32g0xx_it.c \
Core/syscalls.c \
Core/sysmem.c \
Core/system_stm32g0xx.c \
Core/TestProcedures.c \
Core/Utils/float_helper.c \
Core/Utils/OverUnderFlow.c \
Core/Utils/stopwatch.c \
Core/Utils/Stopwatches.c \
Core/Versions/P0047_10.c \
Core/Versions/P0047_33.c \
Core/Versions/P0047_44.c \
Core/Versions/P0047_55.c \
Core/Versions/P0047_78.c \
Core/Versions/P0047_89.c \
Core/Versions/P0048_03.c \
Core/Versions/P0048_25.c \
Core/Versions/P0053_02.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_adc.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_adc_ex.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_cortex.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_dma.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_dma_ex.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_exti.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_flash.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_flash_ex.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_gpio.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_pwr.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_pwr_ex.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_rcc.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_rcc_ex.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_tim.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_tim_ex.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_uart.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_hal_uart_ex.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_ll_adc.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_ll_dma.c \
Drivers/STM32G0xx_HAL_Driver/Src/stm32g0xx_ll_rcc.c

C_OBJECTS := $(C_SOURCES:%.c=$(BUILDFOLDER)/%.o)
# Generate a list of all the dependency files that could exist.
C_DEPENDENCIES := $(C_SOURCES:%.c=$(BUILDFOLDER)/%.d)

ASM_SOURCES := \
Core/Startup/startup_stm32g030c8tx.s

ASM_OBJECTS := $(ASM_SOURCES:%.s=$(BUILDFOLDER)/%.o)

INCLUDE_DIRS := \
Core \
Core/Utils \
Core/Adapters \
Core/Versions \
Core/HS2_A3 \
Core/P0048_xx_alt \
Drivers/STM32G0xx_HAL_Driver/Inc \
Drivers/STM32G0xx_HAL_Driver/Inc/Legacy \
Drivers/CMSIS/Device/ST/STM32G0xx/Include \
Drivers/CMSIS/Include

DEFINES := \
-DSTM32G030xx \
-DUSE_HAL_DRIVER \
-DDEBUG \
-DUSE_FULL_ASSERT \
-DHS2_FW_VERSION=$(HS2_FW_VERSION)

LDSCRIPT = STM32G030C8TX_FLASH.ld

CPU = -mcpu=cortex-m0plus -mfloat-abi=soft -mthumb
DEBUG = -g3
OPTIMIZATION = -O0

CFLAGS =
LDFLAGS = 

# Print size-information:
size: $(TARGET).elf
	$(SIZE) -B $<

# Make BIN-File
$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

# Make HEX-File
$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex --set-start 0x8000000 $< $@

# Link ELF-File
$(TARGET).elf: $(C_OBJECTS) $(ASM_OBJECTS)
	$(CC) $(CPU) -T$(LDSCRIPT) --specs=nosys.specs -Wl,-Map=$(TARGET).map -Wl,--gc-sections -static --specs=nano.specs  -Wl,--start-group -lc -lm -Wl,--end-group $^ -o $@

# Compile C-Code
$(BUILDFOLDER)/Core/main.o: Core/main.c $(BUILDFOLDER)/Core/main.d $(BUILDFOLDER)/.HS2_FW_VERSION_$(HS2_FW_VERSION)
	@mkdir -p $(dir $@)
	$(CC) -c $(CPU) -std=gnu11 $(DEBUG) $(DEFINES) $(patsubst %,-I%,$(INCLUDE_DIRS)) $(OPTIMIZATION) -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF$(BUILDFOLDER)/Core/main.d -MT$(BUILDFOLDER)/Core/main.o --specs=nano.specs $< -o $@

$(BUILDFOLDER)/.HS2_FW_VERSION_$(HS2_FW_VERSION):
	@mkdir -p $(dir $@)
	@touch $@

# Compile C-Code
$(BUILDFOLDER)/%.o: %.c $(BUILDFOLDER)/%.d
	@mkdir -p $(dir $@)
	$(CC) -c $(CPU) -std=gnu11 $(DEBUG) $(DEFINES) $(patsubst %,-I%,$(INCLUDE_DIRS)) $(OPTIMIZATION) -ffunction-sections -fdata-sections -Wall -fstack-usage -MMD -MP -MF$(BUILDFOLDER)/$*.d -MT$(BUILDFOLDER)/$*.o --specs=nano.specs $< -o $@

# Compile Assembler-Code
$(BUILDFOLDER)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) -c $(CPU) $(DEBUG) --specs=nano.specs $< -o $@

# Mention each dependency file as a target so that make does not fail if the file does not yet exist.
$(C_DEPENDENCIES):
	@echo "Dependency file $@ will be created as a side-effect of compilation."

all: $(TARGET).elf $(TARGET).hex $(TARGET).bin size
	@echo "HS2_FW_VERSION=$(HS2_FW_VERSION)"

clean:
	rm -dfr $(BUILDFOLDER)
	rm -f $(TARGET).map
	rm -f $(TARGET).elf
	rm -f $(TARGET).hex
	rm -f $(TARGET).bin

.PHONY: all clean size test

test:
	@echo $(C_OBJECTS)

# Include all dependency files that exist. Use wildcard to avoid failing on non-existent files.
# Be aware that the include line must come after the initial, default target;
# otherwise the included dependency files will abscond with your default target setting.
# It’s fine to add this to the very end of your makefile (or, keep it in a separate makefile and include it).
include $(wildcard $(C_DEPENDENCIES))
