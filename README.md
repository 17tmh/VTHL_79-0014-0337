# 79-0014-0337 / ARM Cortex-M0+ STM32G030C8: Firmware versions for HS2-A3

## Introduction

- This repository contains the source code of all firmware versions for the HS2-A3 punch controller.
- Each firmware turns HS2-A3 hardware into a different HS2-device.
- The predecessor of HS2-A3 is/was HS2-A2.
- All firmware versions for HS2-A3 are the result of a porting process from the former hardware platform (HS2-A2) to the current system (HS2-A3).
- In order to make this process as transparent as possible, this repository also contains the firmware versions for HS2-A2.

## HS2-A3 features

- CPU: STM32G030C8
  - Architecture: Arm 32-bit Cortex M0
  - frequency up to 64 MHz
  - 64 kByte flash memory
  - 8 kByte RAM
  - *no* FPU
  - https://www.st.com/en/microcontrollers-microprocessors/stm32g030c8.html
- 8 digital outputs, 4 can as booster (100V)
- 6 digital inputs
- 4 analog outputs
- 1 RS232
 
## Different firmware versions for HS2-A3

- Depending on the compile macro `HS2_FW_VERSION`, the `makefile` builds a different firmware.
- As can be seen from the following table, not all firmware versions have a direct correspondence to a firmware for HS2-A2.
- However, for all firmware versions commented with **Productive device firmware**, there is a 1:1 correspondence.

| HS2_FW_VERSION | Firmware for HS2-A2  | Firmware for HS2-A3  | HS2-Device        | Comment                           |
|----------------|----------------------|----------------------|-------------------|-----------------------------------|
| 0              |                      | HS2A3_Testing        |                   | For testing/debugging in the lab  |
| 1              | P0053-02             | P0337-00             |                   | For testing in production         |
| 2              | P0048-25             | P0337-10             | 79-0000-0006-02   | Productive device firmware        |
| 3              | P0047-10             | P0337-20             | 79-0000-0007-00   | Productive device firmware        |
| 4              | P0047-55             | P0337-30             | 79-0000-0007-10   | Productive device firmware        |
| 5              | P0047-33             | P0337-40             | 79-0000-0007-20   | Productive device firmware        |
| 6              | P0047-89             | P0337-50             | 79-0000-0007-30   | Productive device firmware        |
| 7              | P0047-78             | P0337-60             | 79-0000-0007-40   | Productive device firmware        |
| 8              | P0047-44             | P0337-70             | 79-0000-0007-50   | Productive device firmware        |

## Repository branches

- `main`: Current state of development
- `release/Vxxx`: Release branch including binaries (Build/\*.elf, Build/\*.hex, Build/\*.map) where xxx = 001, 002, ...
- `longlived/*`: General longliving branches
- `longlived/versions/*`: Mainly intermediate statuses for porting individual versions

## Tools and building

- Tools
  - `make`: msys2 dev environment (79-0061-0014-30) 
  - Compiler: GNU Arm Embedded Toolchain / arm-none-eabi-gcc 13.2.1 (79-0061-0014-05)
  - Eclipse IDE for C/C++ Developers (https://eclipseide.org/)
  - VSCode
  - git
  - Segger JLink with corresponding drivers/tools for flashing/debugging
- IDE integration: Parallel opening in VSCode and Eclipse is recommended:
  - Open directory in VSCode. Workspace settings in `.vscode\settings.json`
  - Import project in Eclipse: 
    - Open Eclipse workspace (anywhere)
	- File -> Import -> Existing Projects into Workspace
- Build:
  - `make -j all`
    - Uses default `HS2_FW_VERSION=0`
	- For different value, e.g. 4: `make -j all HS2_FW_VERSION=3`
  - Note: There is no option for a release build, as the code is adapted for optimisations (empty while loops are optimised away). 
  - Use script `MakeAllVersions.ps1` to build all firmware versions in one go.
  - In Eclipse: Use defined *Build Targets* (green circle) and corresponding *Debug Configurations* for flashing/debugging
    - Check out `Doc/Debugger/HS2-A3_with_Debugger_via_SWD-Adapter.jpg` to see how to connect JLing (mind coloring of the SWD-cable)
- Purpose of `config_filter_eclipse_env_hash.ps1`:
  - Eclipse regularly updates the file `.settings/language.settings.xml` which is sort of a bug and should be ignored.
  - Therefore, change the local git settings by running one `config_filter_eclipse_env_hash.ps1` (**run in PowerShell Core, not in Windows PowerShell since the script is UTF8-encoded!**) when the file appears as changed
  - Upon staging the file, the configured filter is activated, so that the file should immediately disappear from the staged-list

## Source code organisation

- `Drivers/`: HAL-drivers from STM/CMSIS (inserted by STM32CubeIDE, never changed)
- `Core/Startup/`: Startup code (inserted by STM32CubeIDE, never changed)
- `Core/HS2_A3/`: Drivers for interacting with hardware of HS2-A3, based on HAL-drivers
- `Core/Utils/`: Hardware-independent utilities, partly unused
- `Core/Adapters/`: Hardware-dependent stuff
- `Core/Versions/`: A single module for each ported firmware (from HS2-A2 to HS2-A3)
- `Core/P0048_xx_alt/`: Alternative (_alt) portations of P0048-25 and P0048-03 based on an abstraction of the booster logic. This solution was abandoned in favour of the porting process described below. P0048-03 was discontinued anyway. However, the code has not been removed and this solution can be tested at any time by using the functions `P0048_25_main_alt` or `P0048_03_main_alt`.
- `Core/`: Basic things like main, partly inserted by STM32CubeIDE and later adapted; the testing module
- `STM32G030C8TX_FLASH.ld`: Linker script, slightly modified to compile without warning with gcc 13.2.1

## Transparent porting process
	
- As mentioned above, the repository contains the firmware versions for HS2-A2 as well, located in the directory `HS2_A2/`.
- Steps of the porting process:
  1. **Collecting Source Code**: Gather the source code of all firmware versions to port.
  2. **Compilation Check**: Compile (compiler: `tools/PIC_Compiler_CCS_3.179`) to verify binary identity against the once-created hex-files `*_orig.HEX`.
  3. **Refactoring for Porting**: Refactor the source code for easier porting while ensuring binary identity.
     - This involves consolidating all code into a single file per firmware.
     - Compilation and comparison against `*_orig.HEX` can be executed using the script `HS2_A2/build.ps1`.
     - Attention! Compiling may fail if the compiler executable is deeply nested within the file system. To resolve this issue, consider relocating your repository to a more accessible location.
  4. **Documentation of Changes**: Write a script `HS2_A2/replace.ps1` to document further changes to the code (while losing compilability).
  5. **Porting Process**:
     - Begin porting at branch `longlived/PortingFirmware_Start`.
     - Complete porting at branch `longlived/PortingFirmware_End`.
- The original IDE for HS2-A2 is MPLAB IDE v8.92, available via...
  - HL-EL: `000_HL\0014\0337\00\DEV\IDE\` (extract zip-file and execute `setup.exe`)
  - download from [MPLAB Ecosystem](https://www.microchip.com/en-us/tools-resources/archives/mplab-ecosystem) (go to MPLAB IDE Archives and search for `8.92`)
- The following steps help you to get started with MPLAB IDE v8.92:
  - Start the program
  - Creating and building a firmware project:
    - Project -> Project Wizard
    - Device = PIC16F877 (or adapt)
    - Check "Show all installed toolsuits"
    - Select Active Toolsuite = CCS C Compiler ...
    - Check the executable location (wherever your repository with the compiler lies)
    - Create the Project File (.mcp) in the code directory (or somewhere else)
    - Add the main source file (now or later)
    - Build with button "Build All"
  - Flashing PIC device with firmware:
    - Make Sure Microchip MPLAB ICD 2 (Debugger) is connected (driver comes with the IDE installer)
      - see `Doc/Debugger/HS2-A2_with_Debugger_MPLAB-ICD-2.jpg`
    - Programmer -> Select Programmer -> MPLAB ICD 2
    - Click Red/Blue button "Reset and connect to ICD"
    - Afterwards, use buttons to the left for erasing/flashing etc.
  - Use Import... to directly load a hex-file
  6. **Versioning**: The final versioning of the firmware took place later resulting in the changes made in between branches
    - `longlived/Versioning_Start`
    - `longlived/Versioning_End`

## Testing

### ...in the lab

- Use firmware `HS2A3_Testing` (`HS2_FW_VERSION = 0`) for testing HS2-A3 hardware features.
  - It also makes it possible to convert the HS2-A3 into a Fanuc controller. See pictures in `Doc/Fanuc` for the setup.
- Scripts in `Rs232WithPython` allow to communicate with HS-A3 via H+L protocol, if implemented in firmware.
  - Create Python environment with script `CreateEnv.ps1`.
  - Run `read_objDir.py <COMx>` to read the entire object directory.
  - Run `read_adc.py <COMx> -m` to poll ADC (rampos) and show values in a plot.
- See `Doc/HS2-A3_vs_HS2-A2_PunchComparison` for detailed punch comparison between HS2-A3 and HS2-A2.

### ...in production using P0337-00

- Test-Hardware: `Doc/ProductionTest_P0337-00/79-3003-0045-00-lpe5.pdf`
- Principally, everything functions as usual (i.e. compared to an HS2-A2 with firmware P0053-02), but we've incorporated a bit more feedback for the user.
- For this purpose, DO6 (X3-9) and DO7 (X3-10) are utilized.
- **NEW:** Immediately after startup, DO6+DO7 briefly (50ms) blink (=**SuccessSignal**), three times.
- After that, it begins. As before, depending on the switch position at the start, the tests are run in a continuous loop:
  - Switch set to E:
    - SelftestBoost01 (Test1)
    - SelftestDout014 (Test2)
    - SelftestBoost23 (Test3)
    - SelftestDout235 (Test4)
  - Switch set to F:
    - All tests mentioned above
    - SelftestDout67Ana0 (Test5)
    - SelftestComRS232 (Test6)
- **NEW:** After each successful sub-test, there's a SuccessSignal (see above) before the next sub-test starts.
- In the ideal scenario, we let it run for the usual time and then end the successful test.
- However, if a sub-test fails, DO6+DO7 will blink for a long (500ms) time (=**ErrorSignal**) (also NEW). Then, all outputs are turned off.
- If the control is encountered in this state, we can switch to a continuous loop with only this sub-test by turning the switch to the corresponding position (1 to 6). By evaluating SuccessSignal or ErrorSignal, it's then easy to determine which sub-test isn't functioning.

## Updating

- Increment the trailing 2-digit number of the updated version(s)
- Create a new release branch with incremented 3-digit number, where binaries can be found (see [Repository branches](#repository-branches))
- Update this README.md accordingly
- In HL-EL (79-0014-0337-xx)
  - Update the data sheet in `DOC` (for checksums, use `GetHexChecksums.py`)
  - Update the doc ref in `DOC` (for checksums, use `GetHexChecksums.py`)
  - Copy release-binaries to the correct location 

## Further notes

### ADC configuration

- Extensive testing revealed that utilizing DMA induces voltage fluctuations on the analog input pins.
- While ADC results remain accurate concerning the input pins, discrepancies arise regarding the analog input pins of the HS2.
- This suggests that the analog input circuit may not be suitable for this particular application.
- Solution: DMA for ADC not used here!

### Stopwatch module

- Initialize stopwatch functionality by invoking `InitStopWatchHelper()` of `Stopwatches_Init()`
  - Utilizes `TIM16` for StopwatchCoarse.
  - Utilizes `TIM17` for StopwatchFine.
  - Note: The configuration of TIM16 and TIM17 is not integrated into the configuration in `HS2_A3_Firmware.ioc`.

### Linker warning `ELF has a LOAD segment with RWX permissions`

- There might be a preferable solution to utilizing `READONLY` in the linker script.
- Additional resources:
  - [Stack Overflow Discussion](https://stackoverflow.com/questions/73429929/gnu-linker-elf-has-a-load-segment-with-rwx-permissions-embedded-arm-project)
  - [STM32CubeIDE Errata](https://wiki.st.com/stm32mcu/wiki/STM32CubeIDE:STM32CubeIDE_errata_1.15.0)
  - [Red Hat Blog](https://www.redhat.com/en/blog/linkers-warnings-about-executable-stacks-and-segments)
