# HS2-A3

## Branch `longlived/2024-02-15_Versuch_Stefan_Faass`

- Binary: `longlived_2024-02-15_Versuch_Stefan_Faass.hex`
- For building and debugging, import project into STMCubeIDE

## Debug configuration

- STM32CubeIDE:
  - GDB: `c:\ST\STM32CubeIDE_1.13.1\STM32CubeIDE\plugins\com.st.stm32cube.ide.mcu.externaltools.gnu-tools-for-stm32.11.3.rel1.win32_1.1.0.202305231506\tools\bin\arm-none-eabi-gdb.exe`
  - Startup Init
```
target remote localhost:2331
monitor flash device = STM32G030C8
monitor flash breakpoints = 1
monitor flash download = 1
monitor endian little
monitor speed auto
```
  - Startup Run
```
monitor reset 0
```

