# HS2-A3

## Debug configuration

- STM32CubeIDE:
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

## TEST-Pins

- Since no external oscillator is used, wires can be soldered to the dedicated pads. See pictures in directory `TestPins/`
  - `TEST0` = PF0
  - `TEST1` = PF1

## Stopwatch

- Init stopwatch functionality by calling `InitStopWatchHelper()`
  - Uses `TIM16` for StopwatchCoarse
  - Uses `TIM17` for StopwatchFine
  - Note: Configuration of TIM16 and TIM17 is not part of the configuration in `HS2_A3_Firmware.ioc`