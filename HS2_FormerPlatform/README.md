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

## TMP

# Rplacements

```
#define DIN0 porte0
#define DIN1 porte1
#define DIN2 porte2
#define DIN3 porta4
#define DIN4 porta5
#define DIN5 portc0

#define Hs2_DIN0_Get_TMP porte0
#define Hs2_DIN1_Get_TMP porte1
#define Hs2_DIN2_Get_TMP porte2
#define Hs2_DIN3_Get_TMP porta4
#define Hs2_DIN4_Get_TMP porta5
#define Hs2_DIN5_Get_TMP portc0

================================

#define SWITCH_BIT1 portc5
#define SWITCH_BIT2 portc4
#define SWITCH_BIT3 portc3
#define SWITCH_BIT4 portc2

#define Hs2_DIP_VAL1_Get_TMP portc5
#define Hs2_DIP_VAL2_Get_TMP portc4
#define Hs2_DIP_VAL4_Get_TMP portc3
#define Hs2_DIP_VAL8_Get_TMP portc2


====================================

#define DOUT0 portd5
#define DOUT1 portd4
#define DOUT2 portd7
#define DOUT3 portd6
#define DOUT4 portb4
#define DOUT5 portb5
#define DOUT6 portd0
#define DOUT7 portd1


#define Hs2_DOUT0_TMP portd5
#define Hs2_DOUT1_TMP portd4
#define Hs2_DOUT2_TMP portd7
#define Hs2_DOUT3_TMP portd6
#define Hs2_DOUT4_TMP portb4
#define Hs2_DOUT5_TMP portb5
#define Hs2_DOUT6_TMP portd0
#define Hs2_DOUT7_TMP portd1

==========================================

#define BOOST0  portb2
#define BOOST1  portb3
#define BOOST2  portb1
#define BOOST3  portb0

#define Hs2_BOOST0_TMP portb2
#define Hs2_BOOST1_TMP portb3
#define Hs2_BOOST2_TMP portb1
#define Hs2_BOOST3_TMP portb0

========================


#define mHS2_SET_BOOST_0 (BOOST0 = 1)
#define mHS2_CLR_BOOST_0 (BOOST0 = 0)
#define mHS2_SET_BOOST_1 (BOOST1 = 1)
#define mHS2_CLR_BOOST_1 (BOOST1 = 0)
#define mHS2_SET_BOOST_2 (BOOST2 = 1)
#define mHS2_CLR_BOOST_2 (BOOST2 = 0)
#define mHS2_SET_BOOST_3 (BOOST3 = 1)
#define mHS2_CLR_BOOST_3 (BOOST3 = 0)

#define mHS2_SET_BOOST_0 (Hs2_BOOST0_TMP = 1)
#define mHS2_CLR_BOOST_0 (Hs2_BOOST0_TMP = 0)
#define mHS2_SET_BOOST_1 (Hs2_BOOST1_TMP = 1)
#define mHS2_CLR_BOOST_1 (Hs2_BOOST1_TMP = 0)
#define mHS2_SET_BOOST_2 (Hs2_BOOST2_TMP = 1)
#define mHS2_CLR_BOOST_2 (Hs2_BOOST2_TMP = 0)
#define mHS2_SET_BOOST_3 (Hs2_BOOST3_TMP = 1)
#define mHS2_CLR_BOOST_3 (Hs2_BOOST3_TMP = 0)
```