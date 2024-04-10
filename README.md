# HS2-A3

## Todo

- makefile
- insert all code, replace in one swoosh

## Debug configuration

- STM32CubeIDE / Eclipse
  - Debugger: Add full path to your `arm-none-eabi-gdb.exe`
  - Startup Initialization Commands
    ```
    target remote localhost:2331
    monitor flash device = STM32G030C8
    monitor flash breakpoints = 1
    monitor flash download = 1
    monitor endian little
    monitor speed auto
    ```
  - Load image and symbols (checkboxes)
  - Startup Run Commands
    ```
    monitor reset 0
    ```

## ADC

- Extensive tests have shown that the use of DMA leads to voltage changes on the analog input pins. 
- ADC results are correct with respect to the input pins, but incorrect with respect to the analog input pins of the HS2
- It looks like the analog input circuit is unsuitable for this application
- Solution: Do not use DMA!

## TEST-Pins

- Since no external oscillator is used, wires can be soldered to the dedicated pads. See pictures in directory `TestPins/`
  - test_pin0  = PF0
  - test_pin1  = PF1
  - Note: Configuration of TEST0 and TEST1 is not part of the configuration in `HS2_A3_Firmware.ioc`

## Stopwatch

- Init stopwatch functionality by calling `InitStopWatchHelper()`
  - Uses `TIM16` for StopwatchCoarse
  - Uses `TIM17` for StopwatchFine
  - Note: Configuration of TIM16 and TIM17 is not part of the configuration in `HS2_A3_Firmware.ioc`

## Known issues

- In file `P0047_89.c`:
  ```
  #pragma GCC diagnostic push
  #pragma GCC diagnostic ignored "-Wmultistatement-macros"

  // Warning:
  // mMC_SET_STATE is a 2-statement macro but this if withouth braces
  // applies only for the first statement
  // We keep this obvious programming error on purpose!
  if (objDir.ubParm_MODE == 0x03)
      mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);

  #pragma GCC diagnostic pop
  ```

## CubeMX configuration

File: `HS2_A3_Firmware.ioc`
- RCC
  - HSE and LSE disabled
  - HCLK@64MHz from internal clock (HSI-RC@16MHz)
- Digital output signals
  - DOUT0
  - DOUT1
  - DOUT2
  - DOUT3
  - DOUT4
  - DOUT5
  - DOUT6
  - DOUT7
  - BOOST0 (100V for DOUT0)
  - BOOST1 (100V for DOUT1)
  - BOOST2 (100V for DOUT2)
  - BOOST3 (100V for DOUT3)
  - N_ENABLEBOOST
- Digital input signals
  - DIN0
  - DIN1
  - DIN2
  - DIN3
  - DIN4
  - DIN5
  - PGOOD
  - DIP_VAL1
  - DIP_VAL2
  - DIP_VAL4
  - DIP_VAL8
- USART1
  - Mode: Asynchronous
  - Baudrate: 9600
  - Data / Word length (including Parity): 8 Bits
  - Parity: None
  - Stop bits: 1
- TIM14 @ overflowTime_us=200
  - Prescaler: 63
  - Period: 199
- ADC1
  - 12 bit resolution
  - Discontinuous Conversion Mode = enabled
  - Channels: 6, 7, 8
  - Number of Conversions = 3
    - Rank 1: Channel 6
    - Rank 2: Channel 7
    - Rank 3: Channel 8

# Regardin linker warning:

- Probably theres a better solution than using `READONLY` in linker script...
- Further information:
  - https://stackoverflow.com/questions/73429929/gnu-linker-elf-has-a-load-segment-with-rwx-permissions-embedded-arm-project
  - https://wiki.st.com/stm32mcu/wiki/STM32CubeIDE:STM32CubeIDE_errata_1.15.0
  - https://www.redhat.com/en/blog/linkers-warnings-about-executable-stacks-and-segments