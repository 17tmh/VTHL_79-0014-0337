/*********************************************************************
 *
 * Modul	: MCYCLE.H
 * Autor	: Bert Brahmer, H+L hydraulic, D71277 Rutesheim
 * Inhalt	: State Machines für HS2
 *
 * Datum    : 27.02.02/Bra (in Arbeit)
 *            Version zum Test der PIC-C Compiler Eigenschaften
 *
 *********************************************************************
 */
uint8_t ubMcCycle; // Vorunterscheidung des Zyklus : BASIC, PUNCH, FORM
uint8_t ubMcState; // Ablauf innerhalb des Zyklus

#define MC_STATE_BASIC_UNLOCKED ((MC_CYCLE_BASIC << 8) | MC_CYCLE_BASIC_UNLOCKED)
#define MC_STATE_BASIC_LOCKED   ((MC_CYCLE_BASIC << 8) | MC_CYCLE_BASIC_LOCKED)
#define MC_STATE_BASIC_READY    ((MC_CYCLE_BASIC << 8) | MC_CYCLE_BASIC_READY)

#define MC_STATE_HOME           ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_START)
#define MC_STATE_HOME_F_UP      ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_F_UP)
#define MC_STATE_HOME_F_UP_WAIT ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_F_UP_WAIT)
#define MC_STATE_HOME_SEEK_1    ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_SEEK_1)
#define MC_STATE_HOME_SEEK_2    ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_SEEK_2)
#define MC_STATE_HOME_READY     ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_READY)
#define MC_STATE_HOME_TIMEOUT   ((MC_CYCLE_HOME << 8) | MC_CYCLE_HOME_TIMEOUT)

#define MC_STATE_PUNCH             ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_START0)
#define MC_STATE_PUNCH_START1_WAIT ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_START1_WAIT)
#define MC_STATE_PUNCH_START1      ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_START1)
#define MC_STATE_PUNCH_DOWN        ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_DOWN)
#define MC_STATE_PUNCH_UT          ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_UT)
#define MC_STATE_PUNCH_UP          ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_UP)
#define MC_STATE_PUNCH_READY       ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_READY)
#define MC_STATE_PUNCH_OT          ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_OT)
#define MC_STATE_PUNCH_TIMEOUT     ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_TIMEOUT)

#define MC_STATE_FORM             ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_START0)
#define MC_STATE_FORM_START1_WAIT ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_START1_WAIT)
#define MC_STATE_FORM_START1      ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_START1)
#define MC_STATE_FORM_DOWN        ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_DOWN)
#define MC_STATE_FORM_UT_WAIT     ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UT_WAIT)
#define MC_STATE_FORM_UT          ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UT)
#define MC_STATE_FORM_UP          ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UP)
#define MC_STATE_FORM_READY       ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_READY)
#define MC_STATE_FORM_OT          ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_OT)
#define MC_STATE_FORM_TIMEOUT     ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_TIMEOUT)

#define MC_STATE_JOG      ((MC_CYCLE_JOG << 8) | MC_CYCLE_JOG_START)
#define MC_STATE_JOG_WAIT ((MC_CYCLE_JOG << 8) | MC_CYCLE_JOG_WAIT)
#define MC_STATE_JOG_S_DN ((MC_CYCLE_JOG << 8) | MC_CYCLE_JOG_S_DN)
#define MC_STATE_JOG_S_UP ((MC_CYCLE_JOG << 8) | MC_CYCLE_JOG_S_UP)

#define MC_STATE_SEEK         ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_START)
#define MC_STATE_SEEK_DOWN    ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_DOWN)
#define MC_STATE_SEEK_UP      ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_UP)
#define MC_STATE_SEEK_END     ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_END)
#define MC_STATE_SEEK_TIMEOUT ((MC_CYCLE_SEEK << 8) | MC_CYCLE_SEEK_TIMEOUT)

#define MC_STATE_OSC1         ((MC_CYCLE_OSC1 << 8) | MC_CYCLE_OSC1_START)
#define MC_STATE_OSC1_DOWN    ((MC_CYCLE_OSC1 << 8) | MC_CYCLE_OSC1_DOWN)
#define MC_STATE_OSC1_UP      ((MC_CYCLE_OSC1 << 8) | MC_CYCLE_OSC1_UP)
#define MC_STATE_OSC1_END     ((MC_CYCLE_OSC1 << 8) | MC_CYCLE_OSC1_END)
#define MC_STATE_OSC1_TIMEOUT ((MC_CYCLE_OSC1 << 8) | MC_CYCLE_OSC1_TIMEOUT)

#define MC_STATE_OSC2         ((MC_CYCLE_OSC2 << 8) | MC_CYCLE_OSC2_START)
#define MC_STATE_OSC2_DOWN    ((MC_CYCLE_OSC2 << 8) | MC_CYCLE_OSC2_DOWN)
#define MC_STATE_OSC2_UP      ((MC_CYCLE_OSC2 << 8) | MC_CYCLE_OSC2_UP)
#define MC_STATE_OSC2_END     ((MC_CYCLE_OSC2 << 8) | MC_CYCLE_OSC2_END)
#define MC_STATE_OSC2_TIMEOUT ((MC_CYCLE_OSC2 << 8) | MC_CYCLE_OSC2_TIMEOUT)

#define MC_STATE_OSC3         ((MC_CYCLE_OSC3 << 8) | MC_CYCLE_OSC3_START)
#define MC_STATE_OSC3_DOWN    ((MC_CYCLE_OSC3 << 8) | MC_CYCLE_OSC3_DOWN)
#define MC_STATE_OSC3_UP      ((MC_CYCLE_OSC3 << 8) | MC_CYCLE_OSC3_UP)
#define MC_STATE_OSC3_END     ((MC_CYCLE_OSC3 << 8) | MC_CYCLE_OSC3_END)
#define MC_STATE_OSC3_TIMEOUT ((MC_CYCLE_OSC3 << 8) | MC_CYCLE_OSC3_TIMEOUT)

// This 2-line-macro is very risky!
#define mMC_SET_STATE(x)                                                                           \
    ubMcCycle = (x >> 8);                                                                          \
    ubMcState = (x & 0x0FF);

#define MC_CYCLE_BASIC 0x00 // Grundzustand: kein Arbeitshub aktiv
#define MC_CYCLE_HOME  0x01 // Referenzfahrt
#define MC_CYCLE_SEEK  0x02 // POS1 / POS2 anfahren
#define MC_CYCLE_PUNCH 0x03 // Stanzhub
#define MC_CYCLE_FORM  0x04 // Umformhub
#define MC_CYCLE_JOG   0x05 // Jogbetrieb
#define MC_CYCLE_OSC1  0x06 // Oszillierbetrieb
#define MC_CYCLE_OSC2  0x07 // Oszillierbetrieb
#define MC_CYCLE_OSC3  0x08 // Oszillierbetrieb

#define MC_CYCLE_BASIC_LOCKED   0x00 // Nach Power-Up
#define MC_CYCLE_BASIC_UNLOCKED 0x01 // Nach Power-Up
#define MC_CYCLE_BASIC_PARMOK   0x02 // Parameter sind gültig
#define MC_CYCLE_BASIC_READY    0x03 // Referenzpunkt wurde gefahren

#define MC_CYCLE_PUNCH_START0      0x00 // Stanzhub wird gestartet
#define MC_CYCLE_PUNCH_START1_WAIT 0x01 // Warten bis Vorerregung freigegeben
#define MC_CYCLE_PUNCH_START1      0x02 // Stanzhub ist gestartet, noch in OT
#define MC_CYCLE_PUNCH_DOWN        0x03 // Stanzhub hat OT verlassen
#define MC_CYCLE_PUNCH_UT          0x04 // Stanzhub hat UT erreicht
#define MC_CYCLE_PUNCH_UP          0x05 // Stanzhub hat UT wieder verlassen
#define MC_CYCLE_PUNCH_READY       0x06 // Stanzhub wird Ready ausgegeben
#define MC_CYCLE_PUNCH_OT          0x07 // Stanzhub hat OT erreicht
#define MC_CYCLE_PUNCH_TIMEOUT     0x08 // Timeout

#define MC_CYCLE_FORM_START0      0x00
#define MC_CYCLE_FORM_START1_WAIT 0x01
#define MC_CYCLE_FORM_START1      0x02
#define MC_CYCLE_FORM_DOWN        0x03
#define MC_CYCLE_FORM_UT_WAIT     0x04
#define MC_CYCLE_FORM_UT          0x05
#define MC_CYCLE_FORM_UP          0x06
#define MC_CYCLE_FORM_READY       0x07
#define MC_CYCLE_FORM_OT          0x08
#define MC_CYCLE_FORM_TIMEOUT     0x09

#define MC_CYCLE_JOG_START 0x00
#define MC_CYCLE_JOG_WAIT  0x01
#define MC_CYCLE_JOG_S_DN  0x02
#define MC_CYCLE_JOG_S_UP  0x04

#define MC_CYCLE_HOME_START     0x00
#define MC_CYCLE_HOME_F_UP      0x01
#define MC_CYCLE_HOME_F_UP_WAIT 0x02
#define MC_CYCLE_HOME_SEEK_1    0x03
#define MC_CYCLE_HOME_SEEK_2    0x04
#define MC_CYCLE_HOME_READY     0x05
#define MC_CYCLE_HOME_TIMEOUT   0x06

#define MC_CYCLE_SEEK_START   0x00
#define MC_CYCLE_SEEK_DOWN    0x01
#define MC_CYCLE_SEEK_UP      0x02
#define MC_CYCLE_SEEK_END     0x03
#define MC_CYCLE_SEEK_TIMEOUT 0x04

#define MC_CYCLE_OSC1_START   0x00
#define MC_CYCLE_OSC1_DOWN    0x01
#define MC_CYCLE_OSC1_UP      0x02
#define MC_CYCLE_OSC1_END     0x03
#define MC_CYCLE_OSC1_TIMEOUT 0x04

#define MC_CYCLE_OSC2_START   0x00
#define MC_CYCLE_OSC2_DOWN    0x01
#define MC_CYCLE_OSC2_UP      0x02
#define MC_CYCLE_OSC2_END     0x03
#define MC_CYCLE_OSC2_TIMEOUT 0x04

#define MC_CYCLE_OSC3_START   0x00
#define MC_CYCLE_OSC3_DOWN    0x01
#define MC_CYCLE_OSC3_UP      0x02
#define MC_CYCLE_OSC3_END     0x03
#define MC_CYCLE_OSC3_TIMEOUT 0x04

#define MC_SIGNAL_NOP          1
#define MC_SIGNAL_RESET        2
#define MC_SIGNAL_LOCK         3
#define MC_SIGNAL_UNLOCK       4
#define MC_SIGNAL_HOME         5
#define MC_SIGNAL_SEEK_UD_POS1 6
#define MC_SIGNAL_SEEK_UD_POS2 7

#define MC_SIGNAL_PUNCH    10
#define MC_SIGNAL_FORM     20
#define MC_SIGNAL_FORM_END 21

#define MC_SIGNAL_JOG_START 30
#define MC_SIGNAL_JOG_STOP  31
#define MC_SIGNAL_JOG_S_UP  32
#define MC_SIGNAL_JOG_S_DN  33

#define MC_SIGNAL_OSC_START 40
#define MC_SIGNAL_OSC_STOP  41

static void McycleStateMachine(uint8_t ubSignal); // Nur diese Funktion wird von main aufgerufen
static void McycleBasicStateMachine(uint8_t ubSignal); // Grundzustand
static void McyclePunchStateMachine(uint8_t ubSignal); // Stanzhub
static void McycleFormStateMachine(uint8_t ubSignal);  // Umformhub
static void McycleHomeStateMachine(uint8_t ubSignal);  // Home
static void McycleSeekStateMachine(uint8_t ubSignal);  // Position anfahren
static void McycleJogStateMachine(uint8_t ubSignal);   // Joggen
void        McycleOszillate1Statemachine(uint8_t ubSignal);
void        McycleOszillate2Statemachine(uint8_t ubSignal);
void        McycleOszillate3Statemachine(uint8_t ubSignal);

/******************* Ende: MCYCLE.H *********************************************************/
