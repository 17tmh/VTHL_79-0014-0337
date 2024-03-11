## Build
- Compiler:
  - CCS 3.179
  - Path: `$env:PORTABLEAPPS\PIC_Compiler_CCS_3.179\Ccsc.exe`
- Default compiler options with MPLAB 8.92 (replace `main-file.c`):
  `Ccsc.exe main-file.c +FM +DF +LN +T -A +M +Z +Y=9 +EA`
- From docs:
  - `+FM`: Select PCM (14 bit)
  - `+DF`: COFF Debug file
  - `+LNxxx`: Normal list file (The xxx in the following are optional.  If included it sets the file extension.)
  - `+T`: Create call tree (.TRE)
  - `-A`: Do not generate a statistics file
  - `+M`: Generate a symbol file (.SYM)
  - `+Z`: Keep scratch files on disk after compile
  - `+Y=9`: Optimization level x (0-9) (In docs: `+Yx`, 0=Low, 9=High)
  - `+EA`: Show all error messages and all warnings

## MPLAB IDE v8.92

- Start Program
- Create and build project
  - Project -> Project Wizard
  - Device = PIC16F877
  - Check "Show all installed toolsuits"
  - Select Active Toolsuite = CCS C Compiler ...
  - Check the executable location
  - Create Project File in code directory
  - Add the main source file (now or later)
  - Build with button "Build All"
- Flash
  - Make Sure Microchip MPLAB ICD 2 is connected
  - Programmer -> Select Programmer -> MPLAB ICD 2
  - Click Red/Blue button "Reset and connect to ICD"
  - Afterwards, use buttons to the left for erasing/flashing etc.

## Result

- hex-files (alt vom Netz bzw. neu erzeugt) **sind alle binär-identisch**!