#include "P0047_33.h"
#include <stdbool.h>
#include <stdint.h>
#include "stm32g0xx_hal.h"
#include "Hs2DigitalIn.h"
#include "Hs2DigitalOut.h"
#include "SwitchXBit.h"
#include "X301Pins.h"

#define HS2_FW_VERSION_MAJOR 47
#define HS2_FW_VERSION_MINOR 33

// Es folgen die Variablen, welche über die Datenleitung zugänglich sind

static uint8_t ubParm_CMD0; /* 00: Kommando-Code */
// static uint8_t ubParm_res01;   /* 01: reserviert   */
// static uint8_t ubParm_PARM0;   /* 02: Optionaler Parameter für Kommando */
// static uint8_t ubParm_res03;   /* 03: reserviert   */
// static uint8_t ubParm_res04;   /* 04: reserviert   */
// static uint8_t ubParm_SPC_DAT; /* 05: Special data */
static uint8_t ubParm_MODE;  /* 06: Dil Switch   */
static uint8_t ubParm_FLAG0; /* 07: FLAG0 Flags */
                             //     FLAG0.0 = Parameter gültig
                             //     FLAG0.1 = HOME valid
                             //		FLAG0.2 = OT Drift Kompensations Zyklus
                             //		FLAG0.3 = H+L Test Mode (Reserved)

static uint8_t ubParm_STATUS0; /* 08: Status Code während Zyklusbearbeitung */
static uint8_t ubParm_STATUS1; /* 09: Erweiterter Statuscode (z.B.: bei Fehlersituation) */
// static uint16_t uwParm_RAMPOS;    /* 0A: Aktuelle Stößelposition (=AIN0 gefiltert) */
static uint8_t  ubParm_DIN0;      /* 0C: Digitale Eingänge */
static uint8_t  ubParm_UTREACHED; /* 0D: Schaltabstand: PUNCH UT reached */
static uint8_t  ubParm_DOUT0;     /* 0E: Digitale Ausgänge (nur Rücklesen) */
static uint8_t  ubParm_BOOSTREQ;  /* 0F: BOOST Output   */
static uint16_t uwParm_POS1;      /* 10: Position:    Werkzeugwechsel     Low-Byte */
static uint16_t uwParm_POS2;      /* 12: Position:    Startlage bzw. OT       Low-Byte */
static uint16_t uwParm_POS5;      /* 14: Position:    Endlage bzw. UT     Low-Byte */
static uint16_t uwParm_POS6;      /* 16: Position:    Lage für X/Y Freigabe (READY)   Low-Bye */
// static uint8_t ubParm_TIME2;      /* 18: Zeit:    Verweilzeit in UT (für Umformung) */
static uint8_t ubParm_PARM_BOOST; /* 19: Boost Time in ms */
static uint8_t ubParm_PARM_OT1;   /* 1A: Schaltabstand (Incremente) für PUNCH (def.: 40) */
static uint8_t ubParm_PARM_UT1;   /* 1B: Schaltabstand (Incremente) für PUNCH (def.: 40) */
static uint8_t ubParm_PARM_OT2;   /* 1C: Schaltabstand (Incremente) für FORM  (def.:  4) */
static uint8_t ubParm_PARM_UT2;   /* 1D: Schaltabstand (Incremente) für FORM  (def.:  4) */
// static uint16_t uwParm_POS_OT;    /* 1E: Wirksamer OT  */

// Ende der Variablen, welche über die Datenleitung zugänglich sind

static uint8_t ubDilSwitch;
static uint8_t ubDIN0_OLD;     // Vorgänger für Flankenerkennung
static uint8_t ubHS2Flags = 0; // HS2Flags.0 = ACK_BUSY
                               // HS2Flags.1 = OTTIMER
                               // HS2Flags.2 = PUNCHREQ
                               // HS2Flags.3 = FORMREQ
                               // HS2Flags.4 = SEEKFINISH
                               // HS2Flags.5 = OTCORR
                               // HS2Flags.6 = ECO_BOOST
                               // HS2Flags.7 = NO_BOOST

static uint8_t ubHS2Flags2 = 0; // HS2Flags2.0 = Sart_OSC

static uint8_t  ubBoostCounter;
static uint8_t  ubBoostsIn2s;
static uint16_t uwNoBoostTime;
static uint8_t  ubQueuePrescale;
static uint8_t  ubBoostQueue[50];
static uint8_t  ubQueueIndex;

#define HS2_MSG_INIT           0 // 22.07.02/Bra
#define HS2_MSG_WAIT_REC       1 // 22.07.02/Bra
#define HS2_MSG_CHK_DATA       2 // 22.07.02/Bra
#define HS2_MSG_DATA_ERROR     3 // 22.07.02/Bra
#define HS2_MSG_PROCESS_DATA   4 // 22.07.02/Bra
#define HS2_MSG_TX_ACK         5 // 22.07.02/Bra
#define HS2_MSG_WAIT_TX_ACK_OK 6 // 22.07.02/Bra

#define HS2_STATUS1_NOERR    0 // Kein Fehler
#define HS2_STATUS1_RX_CHK   1 // Empfangsfehler, z.B. Checksum
#define HS2_STATUS1_CMD_ERR  2 // Kommandofehler, z.B. Adresse
#define HS2_STATUS1_PARMERR  3 // Keine gültigen Hub-Parameter
#define HS2_STATUS1_STARTERR 4 // Start nicht in POS2

#define HS2_STATUS1_PUNCH_BUSY       10 // PUNCH
#define HS2_STATUS1_PUNCH_TMOUT_OTOT 11
#define HS2_STATUS1_PUNCH_TMOUT_OTUT 12
#define HS2_STATUS1_PUNCH_TMOUT_UTUT 13
#define HS2_STATUS1_PUNCH_TMOUT_UTOT 14
#define HS2_STATUS1_PUNCH_OK         19

#define HS2_STATUS1_FORM_BUSY       20 // FORM
#define HS2_STATUS1_FORM_TMOUT_OTOT 21
#define HS2_STATUS1_FORM_TMOUT_UTOT 22
#define HS2_STATUS1_FORM_OK         29

#define HS2_STATUS1_HOME_BUSY     30 // HOME
#define HS2_STATUS1_HOME_TMOUT_OT 31 // HOME
#define HS2_STATUS1_HOME_TMOUT_UT 32 // HOME
#define HS2_STATUS1_HOME_OK       39

#define HS2_STATUS1_SEEK_BUSY     40 // SEEK
#define HS2_STATUS1_SEEK_TMOUT_UT 41 // SEEK
#define HS2_STATUS1_SEEK_TMOUT_OT 42 // SEEK
#define HS2_STATUS1_SEEK_OK       49

#define HS2_STATUS1_OSC_BUSY       50 // Oszillieren
#define HS2_STATUS1_OSC_TMOUT_OTUT 51 // Oszillieren
#define HS2_STATUS1_OSC_TMOUT_UTOT 52 // Oszillieren

#define HS2_BOOST_REQ0 0x01 // 22.07.02/Bra
#define HS2_BOOST_REQ1 0x02 // 22.07.02/Bra
#define HS2_BOOST_REQ2 0x04 // 22.07.02/Bra
#define HS2_BOOST_REQ3 0x08 // 22.07.02/Bra

#define HS2_ACK_ERROR       0x80 // 22.07.02/Bra
#define HS2_ACK_BUSY        0xFF // 22.07.02/Bra
#define HS2_REQ_WRITE_1BYTE 0x2F // 22.07.02/Bra
#define HS2_REQ_READ        0x40 // 22.07.02/Bra
#define HS2_ACK_WRITE       0x60 // 22.07.02/Bra
#define HS2_ACK_RD1BYTE     0x4F // 22.07.02/Bra

#define HS2_MAX_OBJECTS 0x1F

#define mHS2_GET_FLAG0_PARMOK  (ubParm_FLAG0 & 0x01)
#define mHS2_SET_FLAG0_PARMOK  (ubParm_FLAG0 |= 0x01)
#define mHS2_CLR_FLAG0_PARMOK  (ubParm_FLAG0 &= ~0x01)
#define mHS2_GET_FLAG0_HOMEOK  (ubParm_FLAG0 & 0x02)
#define mHS2_SET_FLAG0_HOMEOK  (ubParm_FLAG0 |= 0x02)
#define mHS2_CLR_FLAG0_HOMEOK  (ubParm_FLAG0 &= ~0x02)
#define mHS2_GET_FLAG0_RESERVE (ubParm_FLAG0 & 0x04)
#define mHS2_SET_FLAG0_RESERVE (ubParm_FLAG0 |= 0x04)
#define mHS2_CLR_FLAG0_RESERVE (ubParm_FLAG0 &= ~0x04)
#define mHS2_GET_FLAG0_HLTEST  (ubParm_FLAG0 & 0x08)
#define mHS2_SET_FLAG0_HLTEST  (ubParm_FLAG0 |= 0x08)
#define mHS2_CLR_FLAG0_HLTEST  (ubParm_FLAG0 &= ~0x08)

#define mHS2_GET_HS2_FLAG_ACK_BUSY   (ubHS2Flags & 0x01)
#define mHS2_SET_HS2_FLAG_ACK_BUSY   (ubHS2Flags |= 0x01)
#define mHS2_CLR_HS2_FLAG_ACK_BUSY   (ubHS2Flags &= ~0x01)
#define mHS2_GET_HS2_FLAG_OTTIMER    (ubHS2Flags & 0x02)
#define mHS2_SET_HS2_FLAG_OTTIMER    (ubHS2Flags |= 0x02)
#define mHS2_CLR_HS2_FLAG_OTTIMER    (ubHS2Flags &= ~0x02)
#define mHS2_GET_HS2_FLAG_PUNCHREQ   (ubHS2Flags & 0x04)
#define mHS2_SET_HS2_FLAG_PUNCHREQ   (ubHS2Flags |= 0x04)
#define mHS2_CLR_HS2_FLAG_PUNCHREQ   (ubHS2Flags &= ~0x04)
#define mHS2_GET_HS2_FLAG_FORMREQ    (ubHS2Flags & 0x08)
#define mHS2_SET_HS2_FLAG_FORMREQ    (ubHS2Flags |= 0x08)
#define mHS2_CLR_HS2_FLAG_FORMREQ    (ubHS2Flags &= ~0x08)
#define mHS2_GET_HS2_FLAG_SEEKFINISH (ubHS2Flags & 0x10)
#define mHS2_SET_HS2_FLAG_SEEKFINISH (ubHS2Flags |= 0x10)
#define mHS2_CLR_HS2_FLAG_SEEKFINISH (ubHS2Flags &= ~0x10)
#define mHS2_GET_HS2_FLAG_OTCORR     (ubHS2Flags & 0x20)
#define mHS2_SET_HS2_FLAG_OTCORR     (ubHS2Flags |= 0x20)
#define mHS2_CLR_HS2_FLAG_OTCORR     (ubHS2Flags &= ~0x20)
#define mHS2_GET_HS2_FLAG_ECO_BOOST  (ubHS2Flags & 0x40)
#define mHS2_SET_HS2_FLAG_ECO_BOOST  (ubHS2Flags |= 0x40)
#define mHS2_CLR_HS2_FLAG_ECO_BOOST  (ubHS2Flags &= ~0x40)
#define mHS2_GET_HS2_FLAG_NO_BOOST   (ubHS2Flags & 0x80)
#define mHS2_SET_HS2_FLAG_NO_BOOST   (ubHS2Flags |= 0x80)
#define mHS2_CLR_HS2_FLAG_NO_BOOST   (ubHS2Flags &= ~0x80)

#define mHS2_GET_HS2_FLAG_START_OSC (ubHS2Flags & 0x01)
#define mHS2_SET_HS2_FLAG_START_OSC (ubHS2Flags |= 0x01)
#define mHS2_CLR_HS2_FLAG_START_OSC (ubHS2Flags &= ~0x01)

#define HS2_CMD_RESET  0x00
#define HS2_CMD_HOME   0x01
#define HS2_CMD_SEEK   0x02
#define HS2_CMD_PUNCH  0x03
#define HS2_CMD_FORM   0x04
#define HS2_CMD_WHEEL  0x05
#define HS2_CMD_JOG    0x06
#define HS2_CMD_GETDA  0x10
#define HS2_CMD_LOCK   0x11
#define HS2_CMD_UNLOCK 0x12

#define HS2_CMD_GETDA_FWREV_MIN 0
#define HS2_CMD_GETDA_FWREV_MAJ 1

#define HS2_MODE_0  0x00
#define HS2_MODE_1  0x01
#define HS2_MODE_2  0x02
#define HS2_MODE_3  0x03
#define HS2_MODE_4  0x04
#define HS2_MODE_5  0x05
#define HS2_MODE_6  0x06
#define HS2_MODE_15 0x0F

#define mHS2_GET_MODE_MUT (ubParm_MODE == 0x00)
#define mHS2_GET_MODE_X   (ubParm_MODE == 0x01)
#define mHS2_GET_MODE_MOT (ubParm_MODE == 0x02)
#define mHS2_GET_MODE_ECO (ubParm_MODE == 0x03)

#define HS2_REFPOS1      180
#define HS2_REFPOS2      200
#define HS2_BOOSTTIME_35 17

#define mHS2_GET_DOUT_L1_DOWN (ubParm_DOUT0 & 0x01)
#define mHS2_SET_DOUT_L1_DOWN (ubParm_DOUT0 |= 0x01)
#define mHS2_CLR_DOUT_L1_DOWN (ubParm_DOUT0 &= ~0x01)
#define mHS2_GET_DOUT_L2_UP   (ubParm_DOUT0 & 0x02)
#define mHS2_SET_DOUT_L2_UP   (ubParm_DOUT0 |= 0x02)
#define mHS2_CLR_DOUT_L2_UP   (ubParm_DOUT0 &= ~0x02)
#define mHS2_GET_DOUT_RAM_UT  (ubParm_DOUT0 & 0x04)
#define mHS2_SET_DOUT_RAM_UT  (ubParm_DOUT0 |= 0x04)
#define mHS2_CLR_DOUT_RAM_UT  (ubParm_DOUT0 &= ~0x04)
#define mHS2_GET_DOUT_SCODE_0 (ubParm_DOUT0 & 0x10)
#define mHS2_SET_DOUT_SCODE_0 (ubParm_DOUT0 |= 0x10)
#define mHS2_CLR_DOUT_SCODE_0 (ubParm_DOUT0 &= ~0x10)
#define mHS2_GET_DOUT_SCODE_1 (ubParm_DOUT0 & 0x20)
#define mHS2_SET_DOUT_SCODE_1 (ubParm_DOUT0 |= 0x20)
#define mHS2_CLR_DOUT_SCODE_1 (ubParm_DOUT0 &= ~0x20)
#define mHS2_GET_DOUT_READY   (ubParm_DOUT0 & 0x40)
#define mHS2_SET_DOUT_READY   (ubParm_DOUT0 |= 0x40)
#define mHS2_CLR_DOUT_READY   (ubParm_DOUT0 &= ~0x40)
#define mHS2_GET_DOUT_NOERROR (ubParm_DOUT0 & 0x80)
#define mHS2_SET_DOUT_NOERROR (ubParm_DOUT0 |= 0x80)
#define mHS2_CLR_DOUT_NOERROR (ubParm_DOUT0 &= ~0x80)
#define mHS2_CLR_DOUT0_ALL    (ubParm_DOUT0 = 0x00)
#define mHS2_CLR_DOUT0_VALVES                                                                      \
    mHS2_CLR_DOUT_L1_DOWN;                                                                         \
    mHS2_CLR_DOUT_L2_UP;

#define mHS2_SET_ENABLE_BOOSTER (Hs2DOut_BoostEnable())
#define mHS2_CLR_ENABLE_BOOSTER (Hs2DOut_BoostDisable())

#define mHS2_GET_BOOSTREQ_0 (ubParm_BOOSTREQ & 0x01)
#define mHS2_SET_BOOSTREQ_0 (ubParm_BOOSTREQ |= 0x01)
#define mHS2_CLR_BOOSTREQ_0 (ubParm_BOOSTREQ &= ~0x01)

#define mHS2_GET_BOOSTREQ_1 (ubParm_BOOSTREQ & 0x02)
#define mHS2_SET_BOOSTREQ_1 (ubParm_BOOSTREQ |= 0x02)
#define mHS2_CLR_BOOSTREQ_1 (ubParm_BOOSTREQ &= ~0x02)

#define mHS2_GET_BOOSTREQ_2 (ubParm_BOOSTREQ & 0x04)
#define mHS2_SET_BOOSTREQ_2 (ubParm_BOOSTREQ |= 0x04)
#define mHS2_CLR_BOOSTREQ_2 (ubParm_BOOSTREQ &= ~0x04)

#define mHS2_GET_BOOSTREQ_3 (ubParm_BOOSTREQ & 0x08)
#define mHS2_SET_BOOSTREQ_3 (ubParm_BOOSTREQ |= 0x08)
#define mHS2_CLR_BOOSTREQ_3 (ubParm_BOOSTREQ &= ~0x08)

#define mHS2_GET_DIN_RUN    (ubParm_DIN0 & 0x01)
#define mHS2_GET_DIN_STEN   (ubParm_DIN0 & 0x02)
#define mHS2_GET_DIN_START1 (ubParm_DIN0 & 0x04)
#define mHS2_GET_DIN_START2 (ubParm_DIN0 & 0x08)
#define mHS2_GET_DIN_UT     (ubParm_DIN0 & 0x10)
#define mHS2_GET_DIN_OT     (ubParm_DIN0 & 0x20)

#define mHS2_GET_DIN_RUN_OLD    (ubDIN0_OLD & 0x01) // P0047-82/Hai
#define mHS2_GET_DIN_START1_OLD (ubDIN0_OLD & 0x04) // P0047-01/Bra
#define mHS2_GET_DIN_START2_OLD (ubDIN0_OLD & 0x08) // P0047-01/Bra

#define mHS2_SET_STATUS0(x) (ubParm_STATUS0 = x)
#define mHS2_GET_STATUS0    (ubParm_STATUS0)
#define mHS2_SET_STATUS1(x) (ubParm_STATUS1 = x)
#define mHS2_GET_STATUS1    (ubParm_STATUS1)

// void main( void);
static void HS2InitVariables(void);
// static uint8_t Hs2MessageHandler(uint8_t);
// static uint8_t Hs2WriteData(void);
// static uint8_t Hs2ReadData(void);
static void Hs2GenerateBoosterSignal(void);
static void Hs2ReadDINs(void);
static void Hs2WriteDOUTs(void);
// void Hs2ReadAIN0(void);
static uint8_t Hs2GetSignal(void);
// static uint8_t HS2ParameterCheck(void);
static void HS2ParmSet1(void);
// static void HS2ParmSet2(void);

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
static uint8_t ubMcCycle; // Vorunterscheidung des Zyklus : BASIC, PUNCH, FORM
static uint8_t ubMcState; // Ablauf innerhalb des Zyklus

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
// static void McycleHomeStateMachine(uint8_t ubSignal);  // Home
// static void McycleSeekStateMachine(uint8_t ubSignal);  // Position anfahren
// static void McycleJogStateMachine(uint8_t ubSignal);   // Joggen
static void McycleOszillate1Statemachine(uint8_t ubSignal);
static void McycleOszillate2Statemachine(uint8_t ubSignal);
static void McycleOszillate3Statemachine(uint8_t ubSignal);

/******************* Ende: MCYCLE.H *********************************************************/

//--------------------------------------------------------------------------------
//
// Modul	: Timer.H
// Autor	: Bert Brahmer, H+L hydraulic, D71277 Rutesheim
// Inhalt	: Header für Timer Modul
//
// Datum    : 02.07.02/Hai (in Arbeit)
//
// Datum    : 31.07.02/Bra P0047-02
//
// Keine statischen Initialisierungen mehr.
// Variablen müssen explizit in "InitVariables" initialisiert werden !!!
//
//--------------------------------------------------------------------------------

#define mTIMER_GET_TMR0RUN (ubTimerFlag & 0x01)
#define mTIMER_GET_TMR1RUN (ubTimerFlag & 0x02)
#define mTIMER_GET_TMR2RUN (ubTimerFlag & 0x04)
#define mTIMER_GET_TMR3RUN (ubTimerFlag & 0x08)

#define mTIMER_SET_TMR0RUN (ubTimerFlag |= 0x01)
#define mTIMER_SET_TMR1RUN (ubTimerFlag |= 0x02)
#define mTIMER_SET_TMR2RUN (ubTimerFlag |= 0x04)
#define mTIMER_SET_TMR3RUN (ubTimerFlag |= 0x08)

#define mTIMER_CLR_TMR0RUN (ubTimerFlag &= ~0x01)
#define mTIMER_CLR_TMR1RUN (ubTimerFlag &= ~0x02)
#define mTIMER_CLR_TMR2RUN (ubTimerFlag &= ~0x04)
#define mTIMER_CLR_TMR3RUN (ubTimerFlag &= ~0x08)

static uint8_t ubTimer0 = 0;
// static uint8_t ubTimerBoostLimit = 80;
static uint8_t  ubTimer1;
static uint16_t uwTimer2;
static uint16_t uwTimer3;
static uint16_t ubTimer1msPrescale;
static uint8_t  ubTimerFlag; // ubTimerFlag.0 = TMR0RUN
                             // ubTimerFlag.1 = TMR1RUN
                             // ubTimerFlag.2 = TMR2RUN
                             // ubTimerFlag.3 = TMR3RUN
                             // ubTimerFlag.4..7 = frei

/*********************************************************************
 *
 * Modul    : HS2.C
 * Autor    : Bert Brahmer, H+L hydraulic, D71277 Rutesheim
 * Inhalt   : Hauptmodul für HS2
 *
 * Datum    : 26.02.02/Bra (in Arbeit)
 *            Programmgerüst.
 *
 *********************************************************************
 */

// #include <16F874.h>
// #fuses HS,NOWDT,NOPROTECT                   // Fuses o.k. ? Für Seriencode: PROTECT !
// #use delay(clock=20000000)

// #define CCS_PIC_C 1

// #ifdef  CCS_PIC_C
// #define HLTYPE_LITTLE_ENDIAN 1              // Variablen: Low-High Byte Folge
// #endif

// #include "hltype.h"

// #define THIS_IS_MCYCLE 1
// #define THIS_IS_HS2 1
// #include "hs2.h"
// #include "mcycle.h"

// #include "mcycle.c"

//*********************************************************************
//
//  Funktion    : void InitVariables( void)
//  Parameter   : -
//  Return      : -
//
//  Initialisierung der Variablen.
//
//*********************************************************************
static void HS2InitVariables()
{
    uint8_t* ubPtr;
    uint8_t  ubCnt;

    ubMcCycle = MC_CYCLE_BASIC; // MCYCLE Variablen Init
    ubMcState = MC_CYCLE_BASIC_LOCKED;

    ubTimer0           = 0; // TIMER Variablen Init
    ubTimer1           = 0;
    uwTimer2           = 0;
    uwTimer3           = 0;
    ubTimer1msPrescale = 0;
    ubTimerFlag        = 0;

    ubDIN0_OLD = 0;            // HS2 Variablen Init
    ubPtr      = &ubParm_CMD0; // 32 Bytes HOST parameter löschen
    ubCnt      = 32;
    while (ubCnt--)
        *ubPtr++ = 0;

    mHS2_CLR_ENABLE_BOOSTER;   // Default: aus
    ubParm_PARM_BOOST = 4 * 5; // Default: 4 ms * 5 kHz

    ubDIN0_OLD   = 0;
    ubParm_DOUT0 = 0;
    ubHS2Flags   = 0;
    ubHS2Flags2  = 0;
    ubDilSwitch  = 0;

    for (ubCnt = 0; ubCnt < 50; ubCnt++)
    {
        ubBoostQueue[ubCnt] = 0;
    }

    ubBoostCounter  = 0;
    ubBoostsIn2s    = 0;
    uwNoBoostTime   = 0;
    ubQueuePrescale = 0;
    ubQueueIndex    = 0;

    return;
}

//*********************************************************************
//
//  Funktion    : void InitParameters( void)
//  Parameter   : -
//  Return      : -
//
//  Initialisierung der Maschinenparameter
//
//*********************************************************************
static void HS2InitParameters()
{
    mHS2_CLR_ENABLE_BOOSTER;   // Hier ausgeschaltet wegen Simulator Eingängen!!!
    ubParm_PARM_BOOST = 4 * 5; // 4 ms * 5 kHz
    ubParm_MODE       = ubDilSwitch;
    switch (ubParm_MODE)
    {
    case HS2_MODE_0: // MUT

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_2: // MOT

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_3: // ECO

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_4: // MOT OSC1

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_5: // MOT OSC2

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_6: // MOT OSC3

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_15: // Selbsttest

#ifdef selbsttest
        selftest();
#endif
        break;

    default:

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_CLR_ENABLE_BOOSTER; // Hier AUSgeschaltet wegen Simulator Eingängen!!!
        break;
    }

    ubDIN0_OLD   = 0;
    ubParm_DOUT0 = 0;
    ubHS2Flags   = 0;
    return;
}

//*********************************************************************
//
//  Funktion    : void HS2ParmSet1( void)
//  Parameter   : -
//  Return      : -
//
//  Parametersatz Nr. 1 wird aktiviert
//
//
//*********************************************************************
static void HS2ParmSet1(void)
{
    uwParm_POS1      = 1;
    uwParm_POS2      = 1;
    uwParm_POS5      = 1;
    uwParm_POS6      = 1;
    ubParm_PARM_OT1  = 1;
    ubParm_PARM_UT1  = 1;
    ubParm_PARM_OT2  = 1;
    ubParm_PARM_UT2  = 1;
    ubParm_UTREACHED = 1;
    return;
}

//*********************************************************************
//
//  Funktion    : void HS2ParmSet2( void)
//  Parameter   : -
//  Return      : -
//
//  Parametersatz Nr. 2 wird aktiviert
//
//
//*********************************************************************
// static void HS2ParmSet2(void)
//{
//    ubParm_PARM_OT1 = 0;
//    ubParm_PARM_UT1 = 0;
//    ubParm_PARM_OT2 = 0;
//    ubParm_PARM_UT2 = 0;
//    ubParm_UTREACHED = 0;
//    return;
//}

//*********************************************************************
//
//  Funktion    : void Hs2ReadDINs( void )
//  Parameter   : -
//  Return      : -
//
//  Digitale Eingänge lesen und im Processabbild abspeichern
//
//*********************************************************************
static void Hs2ReadDINs(void)
{
    // Dil-Switch einlesen
    ubDilSwitch = SwitchXBit_getValue(4);

    // DINs einlesen
    Hs2DInUpdate();

    if (Hs2DIn_IsHigh(0))
        (ubParm_DIN0 |= 0x01);
    else
        (ubParm_DIN0 &= ~0x01);

    if (Hs2DIn_IsHigh(1))
        (ubParm_DIN0 |= 0x02);
    else
        (ubParm_DIN0 &= ~0x02);

    if (Hs2DIn_IsHigh(2))
        (ubParm_DIN0 |= 0x04);
    else
        (ubParm_DIN0 &= ~0x04);

    if (Hs2DIn_IsHigh(3))
        (ubParm_DIN0 |= 0x08);
    else
        (ubParm_DIN0 &= ~0x08);

    if (Hs2DIn_IsHigh(4))
        (ubParm_DIN0 |= 0x10);
    else
        (ubParm_DIN0 &= ~0x10);

    if (Hs2DIn_IsHigh(5))
        (ubParm_DIN0 |= 0x20);
    else
        (ubParm_DIN0 &= ~0x20);
}

//*********************************************************************
//
//  Funktion    : void Hs2WriteDOUTs( void )
//  Parameter   : -
//  Return      : -
//
//  Digitale Ausgange entsprechend Processabbild setzen
//
//*********************************************************************
static void Hs2WriteDOUTs(void)
{
    //    disable_interrupts(GLOBAL); // P0047-01/Bra

    if (ubParm_DOUT0 & 0x01)
        Hs2DOut_SetOutput(0, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(0, LEVEL_LOW);

    if (ubParm_DOUT0 & 0x02)
        Hs2DOut_SetOutput(1, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(1, LEVEL_LOW);

    if (ubParm_DOUT0 & 0x04)
        Hs2DOut_SetOutput(2, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(2, LEVEL_LOW);

    if (ubParm_DOUT0 & 0x08)
        Hs2DOut_SetOutput(3, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(3, LEVEL_LOW);

    if (ubParm_DOUT0 & 0x10)
        Hs2DOut_SetOutput(4, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(4, LEVEL_LOW);

    if (ubParm_DOUT0 & 0x20)
        Hs2DOut_SetOutput(5, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(5, LEVEL_LOW);

    if (ubParm_DOUT0 & 0x40)
        Hs2DOut_SetOutput(6, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(6, LEVEL_LOW);

    if (ubParm_DOUT0 & 0x80)
        Hs2DOut_SetOutput(7, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(7, LEVEL_LOW);

    Hs2DOutUpdate();
    //    enable_interrupts(GLOBAL); // P0047-01/Bra
}

//*********************************************************************
//
//  Funktion    : void Hs2ReadAIN0( void )
//  Parameter   : -
//  Return      : -
//
//  Analogeingang AIN0 lesen ( neuer Wert steht nach 4 Aufrufen
//  zur Verfügung )
//
//*********************************************************************
// void Hs2ReadAIN0(void)
//{
//    static uint16_t uwBuf[4];
//
//    if (!adgo) // Wandlung beendet ?
//    {
//        uwBuf[3] = uwBuf[2]; // FIFO buffer - the hard way
//        uwBuf[2] = uwBuf[1]; // ohne Pointer oder Zeiger
//        uwBuf[1] = uwBuf[0];
//        uwBuf[0] = ((uint16_t)ADRESH) << 8;
//        uwBuf[0] += (uint16_t)ADRESL;
//        adgo = 1;                                                  // Nächste Wandlung starten
//        uwParm_RAMPOS = uwBuf[0] + uwBuf[1] + uwBuf[2] + uwBuf[3]; // Gleitender Mittelwert
//    }
//}

//*********************************************************************
//
//  Funktion    : uint8_t Hs2GetSignal( void )
//  Parameter   : -
//  Return      : Signalbyte
//
//  Auswertung der Eingangssignale zur Übergabe an Maschienencyclen
//
//
//*********************************************************************

static uint8_t Hs2GetSignal(void)
{
    uint8_t ubSig;

    ubSig = MC_SIGNAL_NOP; // Vorbelegen

    if (mHS2_GET_HS2_FLAG_SEEKFINISH) // Gerade fertig mit SEEK ?
    {
        mHS2_CLR_HS2_FLAG_SEEKFINISH; // o.k. -> wird jetzt berücksichtigt

        if (mHS2_GET_HS2_FLAG_PUNCHREQ // Währed SEEK ?
            && mHS2_GET_DIN_START1     // .. und steht noch an ?
        )
        {
            ubSig = MC_SIGNAL_PUNCH; // PUNCH wurde zwischenzeitlich angefordert
        }

        if (mHS2_GET_HS2_FLAG_FORMREQ // Während SEEK
            && mHS2_GET_DIN_START2    // .. und steht noch an ?
        )
        {
            ubSig = MC_SIGNAL_FORM; // FORM  wurde zwischenzeitlich angefordert
        }
    }

    if (mHS2_GET_DIN_START1 && mHS2_GET_DIN_START2) // Hi auf START1 + START2
        return (MC_SIGNAL_NOP);                     // Ungültig

    if (mHS2_GET_DIN_START1 && !mHS2_GET_DIN_START1_OLD) // Punch
    {
        if (mHS2_GET_DIN_STEN)
        {
            switch (ubParm_MODE)
            {
            case 4:
            case 5:
            case 6:
                mHS2_SET_HS2_FLAG_START_OSC;
                ubSig = MC_SIGNAL_OSC_START;
                break;
            default:
                ubSig = MC_SIGNAL_PUNCH;    // Cylce Type 0: Punch
                mHS2_SET_HS2_FLAG_PUNCHREQ; // Request speichern
                break;
            }
        }
        else
        {
            return (MC_SIGNAL_NOP); // Ungültig
        }
    }

    if (!mHS2_GET_DIN_START1 && mHS2_GET_DIN_START1_OLD) // Hi-Low auf START2
    {
        ubSig = MC_SIGNAL_OSC_STOP; // Cylce Type : Mark
    }

    if (mHS2_GET_DIN_START2 && !mHS2_GET_DIN_START2_OLD) // Lo-Hi auf START2
    {
        if (mHS2_GET_DIN_STEN)
        {
            ubSig = MC_SIGNAL_FORM;    // Cylce Type : Mark
            mHS2_SET_HS2_FLAG_FORMREQ; // Request speichern
        }
        else
        {
            return (MC_SIGNAL_NOP); // Ungültig
        }
    }

    if (!mHS2_GET_DIN_START2 && mHS2_GET_DIN_START2_OLD) // Hi-Low auf START2
    {
        ubSig = MC_SIGNAL_FORM_END; // Cylce Type : Mark
    }

    return ubSig;
}

//*********************************************************************
//
//  Funktion    : void Hs2GenerateBoosterSignal( void )
//  Parameter   : -
//  Return      : -
//
//  Bearbeitung Boostanforderungen
//
//
//*********************************************************************
static void Hs2GenerateBoosterSignal(void)
{
    //    disable_interrupts(GLOBAL); // P0047-01/Bra

    if (!mTIMER_GET_TMR1RUN && ubParm_BOOSTREQ)
    {
        if (mHS2_GET_HS2_FLAG_NO_BOOST)
        {
            ubParm_BOOSTREQ = 0;
        }
        else
        {
            ubBoostCounter++;

            switch (ubParm_BOOSTREQ)
            {
            case HS2_BOOST_REQ0:

                mHS2_CLR_BOOSTREQ_0;
                Hs2DOut_SetBoost(0, LEVEL_HIGH);
                break;

            case HS2_BOOST_REQ1:

                mHS2_CLR_BOOSTREQ_1;
                Hs2DOut_SetBoost(1, LEVEL_HIGH);
                break;

            case HS2_BOOST_REQ2:

                mHS2_CLR_BOOSTREQ_2;
                Hs2DOut_SetBoost(2, LEVEL_HIGH);
                break;

            case HS2_BOOST_REQ3:

                mHS2_CLR_BOOSTREQ_3;
                Hs2DOut_SetBoost(3, LEVEL_HIGH);
                break;

            default:
                ubParm_BOOSTREQ = 0;
                break;
            }

            if (mHS2_GET_HS2_FLAG_ECO_BOOST)
            {
                ubTimer1 = HS2_BOOSTTIME_35;
                mHS2_CLR_HS2_FLAG_ECO_BOOST;
            }
            else
            {
                ubTimer1 = ubParm_PARM_BOOST;
            }
            mTIMER_SET_TMR1RUN;
        }
    }

    //    enable_interrupts(GLOBAL); // P0047-01/Bra
}

//--------------------------------------------------------------------------------
//
//  Funktion    : void HS2ParameterCheck( void )
//  Parameter   : Daten in ubParm_xxxx
//  Return      : 0 - O.k.
//                1 - Parameter Fehler
//
// Alle Positionen: 0..4095
// OT / UT Schaltabstände: > 0
// OT :! POS2
//
//--------------------------------------------------------------------------------
// static uint8_t HS2ParameterCheck()
//{
//    if (uwParm_POS1 == 0 || uwParm_POS1 >= 4096)
//        return (1);
//    if (uwParm_POS2 == 0 || uwParm_POS2 >= 4096)
//        return (1);
//    if (uwParm_POS5 == 0 || uwParm_POS5 >= 4096)
//        return (1);
//    if (uwParm_POS6 == 0 || uwParm_POS6 >= 4096)
//        return (1);
//    if (ubParm_PARM_OT1 == 0)
//        return (1);
//    if (ubParm_PARM_OT2 == 0)
//        return (1);
//    if (ubParm_PARM_UT1 == 0)
//        return (1);
//    if (ubParm_PARM_UT2 == 0)
//        return (1);
//
//    return (0);
//}

//------------------------------ Ende:HS2.C -------------------------------------

/*********************************************************************
 *
 * Modul        : MCYCLE.C
 * Autor        : Bert Brahmer, H+L hydraulic, D71277 Rutesheim
 * Inhalt       : State Machines für HS2
 *
 * Datum    : 26.02.02/Bra (in Arbeit)
 *            Version zum Test der PIC-C Compiler Eigenschaften
 *
 *********************************************************************
 */

static void McycleStateMachine(uint8_t ubSignal)
{
    switch (ubSignal) // Globale Signale
    {
    case MC_SIGNAL_LOCK: // LOCK Signal

        mHS2_CLR_DOUT0_ALL;
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        break;

    case MC_SIGNAL_UNLOCK: // UNLOCK Signal

        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;
    default:

        break;
    } // Ende der globalen Signalverarbeitung

    switch (ubMcCycle) // Zustandsautomat
    {
    case MC_CYCLE_BASIC: // BASIC: kein Zyklus aktiv

        McycleBasicStateMachine(ubSignal);
        break;

    case MC_CYCLE_HOME: // HOME: Referenzfahrt läuft

        break;

    case MC_CYCLE_SEEK: // SEEK: POS1/2 wird angefahren

        break;

    case MC_CYCLE_PUNCH: // PUNCH: Stanzzyklus läuft

        McyclePunchStateMachine(ubSignal);
        break;

    case MC_CYCLE_FORM: // FORM: Prägezyklus läuft

        McycleFormStateMachine(ubSignal);
        break;

    case MC_CYCLE_JOG:

        break;

    case MC_CYCLE_OSC1:
        McycleOszillate1Statemachine(ubSignal);
        break;

    case MC_CYCLE_OSC2:
        McycleOszillate2Statemachine(ubSignal);
        break;

    case MC_CYCLE_OSC3:
        McycleOszillate3Statemachine(ubSignal);
        break;
    default:

        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        break;
    } // Ende des Zustandsautomaten

    return;
}

//*********************************************************************
//
//  Funktion    : void McycleBasicStateMachine( uint8_t ubSignal )
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft, wenn kein Maschinenzyklus (PUNCH, FORM, etc)
// aktiv ist.
//
//*********************************************************************
static void McycleBasicStateMachine(uint8_t ubSignal)
{
    if (ubMcCycle != MC_CYCLE_BASIC) // Durch globales Signal geändert ?
        return;

    switch (ubMcState) // Zustands-Automat
    {
    case MC_CYCLE_BASIC_LOCKED: // Alles aus

        mHS2_CLR_DOUT0_ALL;
        Hs2DOut_SetBoost(0, LEVEL_LOW);
        Hs2DOut_SetBoost(1, LEVEL_LOW);
        Hs2DOut_SetBoost(2, LEVEL_LOW);
        Hs2DOut_SetBoost(3, LEVEL_LOW);
        switch (ubParm_STATUS1)
        {
        case 11:
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            break;
        case 12:
            mHS2_SET_DOUT_SCODE_0;
            break;
        case 13:
            mHS2_SET_DOUT_SCODE_0;
            mHS2_SET_DOUT_SCODE_1;
            break;
        case 14:
            mHS2_SET_DOUT_SCODE_1;
            break;
        case 21:
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            break;
        case 22:
            mHS2_SET_DOUT_SCODE_1;
            break;
        case 51:
            mHS2_CLR_DOUT_SCODE_0;
            mHS2_CLR_DOUT_SCODE_1;
            break;
        case 52:
            mHS2_SET_DOUT_SCODE_1;
            break;
        default:
            break;
        }
        break;

    case MC_CYCLE_BASIC_UNLOCKED: // Alles aus

        mHS2_CLR_DOUT0_VALVES;
        Hs2DOut_SetBoost(0, LEVEL_LOW);
        Hs2DOut_SetBoost(1, LEVEL_LOW);
        Hs2DOut_SetBoost(2, LEVEL_LOW);
        Hs2DOut_SetBoost(3, LEVEL_LOW);
        mHS2_CLR_DOUT_SCODE_0;
        mHS2_CLR_DOUT_SCODE_1;
        if (mHS2_GET_FLAG0_PARMOK) // Unlocked
        {
            mHS2_SET_DOUT_NOERROR;               // Fehlerbit löschen !
            mMC_SET_STATE(MC_STATE_BASIC_READY); // Dann bei guten parameter auch READY
        }
        break;

    case MC_CYCLE_BASIC_READY: // Signalauswertung wenn ready

        switch (ubSignal)
        {
        case MC_SIGNAL_PUNCH:

            mMC_SET_STATE(MC_STATE_PUNCH); // PUNCH starten
            break;

        case MC_SIGNAL_FORM:

            mMC_SET_STATE(MC_STATE_FORM); // FORM starten
            break;

        case MC_SIGNAL_OSC_START:

            switch (ubParm_MODE)
            {
            case 4:
                mMC_SET_STATE(MC_STATE_OSC1); // Oszillieren 1 starten
                break;
            case 5:
                mMC_SET_STATE(MC_STATE_OSC2); // Oszillieren 2 starten
                break;
            case 6:
                mMC_SET_STATE(MC_STATE_OSC3); // Oszillieren 3 starten
                break;
            default:
                break;
            }
            break;

        default:

            break;
        }

        if (ubParm_MODE == 4 || ubParm_MODE == 5 || ubParm_MODE == 6)
        {
            if (!mHS2_GET_HS2_FLAG_NO_BOOST)
            {
                mHS2_SET_DOUT_NOERROR;
            }
        }
        // READY erzeugen: ------------------------------------------------
        //
        //  - Parameter müssen gut sein
        //  - Stößel muß in OT sein
        //

        if (mHS2_GET_FLAG0_PARMOK) // Wenn parameter gültig ?
        {
            if (mHS2_GET_DIN_OT) // Stössel oben
            {
                mHS2_CLR_DOUT_L2_UP;
                if (mHS2_GET_MODE_ECO && mHS2_GET_HS2_FLAG_OTCORR)
                {
                    mHS2_CLR_HS2_FLAG_OTCORR;
                    mHS2_SET_HS2_FLAG_ECO_BOOST;
                    mHS2_SET_BOOSTREQ_0; // und Schnellerregen
                }
                mHS2_SET_FLAG0_HOMEOK;               // Erfolg merken
                mHS2_SET_STATUS1(HS2_STATUS1_NOERR); // Status
                mHS2_SET_DOUT_READY;
            }
            else
            {
                mHS2_SET_DOUT_L2_UP;
                mHS2_SET_HS2_FLAG_OTCORR;
                mHS2_CLR_DOUT_READY;
            }
        }

        break;

    default: // Ungültiger Zustand !!!

        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Im Zweifel alles Aus
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        break;
    } // Ende des Zustands-Automat

    return;
}

//*********************************************************************
//
//  Funktion    : void McyclePunchStateMachine(  uint8_t ubSignal )
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines PUNCH Zyklus.
//
//*********************************************************************
static void McyclePunchStateMachine(uint8_t ubSignal)
{
    switch (ubMcState)
    {
    case MC_CYCLE_PUNCH_START0:

        mHS2_CLR_HS2_FLAG_PUNCHREQ;               // Request Flag löschen
        mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_BUSY); // Status

        if (!mHS2_GET_DIN_OT) // Nur in OT starten
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in POS2
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                  // Fehler !
            return;
        }

        mHS2_CLR_DOUT0_VALVES;
        mHS2_SET_HS2_FLAG_ACK_BUSY;       // Busy Flag setzen
        mHS2_SET_STATUS0(MC_CYCLE_PUNCH); // Neuer Status
        mHS2_CLR_DOUT_READY;              // Zyklus aktiv
        mHS2_CLR_DOUT_SCODE_0;            // Zylinder in OT
        mHS2_CLR_DOUT_SCODE_1;
        mHS2_SET_DOUT_L1_DOWN; // Zylinder ausfahren
        mHS2_SET_BOOSTREQ_0;   // und Schnellerregen
        uwTimer2 = 10;         // Zeitverzögerung für Vorerregung Stössel UP 10ms
        mTIMER_SET_TMR2RUN;    // Timer starten
        uwTimer3 = 5000;       // Timeoutcounter vorbelegen 5000 ms Global 5s
        mTIMER_SET_TMR3RUN;    // Timer starten
        mMC_SET_STATE(MC_STATE_PUNCH_START1_WAIT); // Nächster Zustand
        break;

    case MC_CYCLE_PUNCH_START1_WAIT:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_SET_DOUT_SCODE_0; // Zylinder nicht in OT
        }
        if (!mTIMER_GET_TMR2RUN) // Wartezeit abgelaufen?
        {
            mMC_SET_STATE(MC_STATE_PUNCH_DOWN); // Ja => weiter
        }
        break;

    case MC_CYCLE_PUNCH_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_SET_DOUT_SCODE_0;            // Zylinder nicht in OT
            mHS2_SET_DOUT_L2_UP;              // L2 UP vorerregen
            mMC_SET_STATE(MC_STATE_PUNCH_UT); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OTOT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);          // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_UT:

        if (mHS2_GET_DIN_UT) // UT erreicht ?
        {
            mHS2_SET_DOUT_RAM_UT;  // Signal Ram in UT
            mHS2_SET_DOUT_SCODE_1; // Zylinder in UT
            if (mHS2_GET_MODE_MOT || mHS2_GET_MODE_ECO)
            {
                mHS2_CLR_DOUT_L1_DOWN; // L1 aus ( hoch )
                mHS2_SET_BOOSTREQ_1;   // und Schnellerregen
            }
            mMC_SET_STATE(MC_STATE_PUNCH_UP); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OTUT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);          // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_UP:

        if (!mHS2_GET_DIN_UT) // UT verlassen ?
        {
            mHS2_CLR_DOUT_SCODE_0; // Zylinder hat UT verlassen
            if (mHS2_GET_MODE_MUT)
            {
                mHS2_CLR_DOUT_L1_DOWN; // L1 stromlos
                uwTimer2 = 5;          // Zeitverzögerung für Abschaltung L2
                mTIMER_SET_TMR2RUN;    // Timer starten
            }
            if (mHS2_GET_MODE_MOT)
            {
                mHS2_CLR_DOUT_L2_UP; // L2 stromlos
            }
            mMC_SET_STATE(MC_STATE_PUNCH_READY); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UTUT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);          // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_READY:

        if (!mTIMER_GET_TMR2RUN && mHS2_GET_MODE_MUT) // Wartezeit abgelaufen?
        {
            mHS2_CLR_DOUT_L2_UP; // L2 stromlos
        }

        if (mHS2_GET_DIN_OT) // OT erreicht ?
        {
            if (mHS2_GET_MODE_ECO)
            {
                mHS2_SET_HS2_FLAG_ECO_BOOST;
                mHS2_SET_BOOSTREQ_0; // und Schnellerregen
            }
            mHS2_CLR_DOUT_RAM_UT;       // Mit Ready Signal RAM In UT löschen
            mHS2_CLR_DOUT_L2_UP;        // L2 stromlos
            mHS2_CLR_DOUT_SCODE_1;      // Zylinder wieder in OT
            mHS2_CLR_HS2_FLAG_PUNCHREQ; // Request Flag löschen
            mHS2_SET_DOUT_READY;        // Ready ausgeben
            mHS2_CLR_DOUT0_VALVES;      // Alles aus
        }
        if (mHS2_GET_DOUT_READY)
        {
            if (ubSignal == MC_SIGNAL_PUNCH) // Sofortiger Neustart?
            {
                mMC_SET_STATE(MC_STATE_PUNCH); // Gleich wieder starten
            }
            else
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_OK); // Status
                mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Nicht mehr Busy
                mHS2_SET_STATUS0(MC_CYCLE_BASIC);       // Neuer Status
                mTIMER_CLR_TMR3RUN;                     // TIMER wieder freigeben
                mMC_SET_STATE(MC_STATE_BASIC_READY);
            }
        }
        if (!mTIMER_GET_TMR3RUN && !mHS2_GET_DOUT_READY) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);          // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_TIMEOUT:

        // STATUS1 wurde bereits gesetzt, je nach Ursache !
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC); // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR; // Fehler !
        mHS2_CLR_FLAG0_HOMEOK; // Schief gegangen
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC); // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED);
        mHS2_CLR_DOUT_NOERROR; // Fehler !
        mHS2_CLR_FLAG0_HOMEOK; // Schief gegangen
        break;
    }

    return;
}

//*********************************************************************
//
//  Funktion    : void McycleFormStateMachine( ubSignal);
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines FORM Zyklus.
//
//*********************************************************************
static void McycleFormStateMachine(uint8_t ubSignal)
{
    switch (ubMcState)
    {
    case MC_CYCLE_FORM_START0:

        mHS2_CLR_HS2_FLAG_FORMREQ;               // Request Flag löschen
        mHS2_SET_STATUS1(HS2_STATUS1_FORM_BUSY); // Status

        if (!mHS2_GET_DIN_OT) // Nur in OT starten
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in POS2
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                  // Fehler !
        }

        mHS2_SET_HS2_FLAG_ACK_BUSY;      // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_FORM); // Status = Prägen
        mHS2_CLR_DOUT0_VALVES;           // Alle Ventile aus
        mHS2_CLR_DOUT_READY;             // Zyklus aktiv
        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;               // und Schnellerregen
        uwTimer3 = 5000;                   // Timeoutcounter vorbelegen 5000 ms Global 5s
        mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_FORM_DOWN); // nächster Zustand
        break;

    case MC_CYCLE_FORM_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_SET_DOUT_SCODE_0;           // Zylinder nicht in OT
            mMC_SET_STATE(MC_STATE_FORM_UT); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OTOT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);          // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_FORM_UT:

        if (ubSignal == MC_SIGNAL_FORM_END)
        {
            mHS2_CLR_DOUT_SCODE_0; // Zylinder zurück nach OT
            mHS2_SET_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L1_DOWN; // Spule Down stromlos
            if (mHS2_GET_MODE_ECO)
            {
                mHS2_SET_DOUT_L2_UP; // Spule Up bestromen
                mHS2_SET_BOOSTREQ_1; // und Schnellerregen
            }
            uwTimer3 = 5000;                 // Timeoutcounter vorbelegen 5000 ms Global 5s
            mTIMER_SET_TMR3RUN;              // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_FORM_UP); // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_UP:

        if (mHS2_GET_DIN_OT) // OT erreicht ?
        {
            mHS2_CLR_DOUT0_VALVES; // Ausgänge aus
            mHS2_CLR_DOUT_SCODE_1; // Zylinder zurück nach OT
            if (mHS2_GET_MODE_ECO)
            {
                mHS2_SET_HS2_FLAG_ECO_BOOST;
                mHS2_SET_BOOSTREQ_0; // und Schnellerregen
            }
            mMC_SET_STATE(MC_STATE_FORM_READY); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);          // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_READY:

        mHS2_SET_DOUT_READY;             // Ready ausgeben
        mHS2_CLR_HS2_FLAG_FORMREQ;       // Request Flag löschen
        mMC_SET_STATE(MC_STATE_FORM_OT); // Fertig

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);          // Fehler
        }
        break;

    case MC_CYCLE_FORM_OT:

        if (ubSignal == MC_SIGNAL_FORM) // Neustart?
        {
            ubMcState = MC_CYCLE_FORM_START0; // Ja, gleich wieder starten
        }
        else
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_OK); // Status
            mHS2_CLR_HS2_FLAG_ACK_BUSY;            // Nein, Zyklus nicht mehr aktiv
            mTIMER_CLR_TMR3RUN;                    // TIMER wieder freigeben
            mMC_SET_STATE(MC_STATE_BASIC_READY);   // Zurück
        }
        break;

    case MC_CYCLE_FORM_TIMEOUT: // Timeout Behandlung

        // STATUS1 wurde bereits je nach Ursache gesetzt
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;
    }

    return;
}

//*********************************************************************
//
//  Funktion    : void McycleHomeStateMachine( ubSignal );
//  Parameter   : Signal von Ausen
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung des Referenzfahrens
//
//*********************************************************************
// static void McycleHomeStateMachine(uint8_t ubSignal)
//{
//
//    return;
//}

//*********************************************************************
//
//  Funktion    : void McycleSeekStateMachine( uint8_t ubSignal )
//  Parameter   : Signal
//  Return      : -
//  Aktion      : SEEK kommando ausführen
//
//  OT Controlle + Korrektur
//
//*********************************************************************
// static void McycleSeekStateMachine(uint8_t ubSignal)
//{
//    return;
//}
//*********************************************************************
//
//  Funktion    : void McycleJogStateMachine( ubSignal );
//  Parameter   : Externe Signale
//  Return      : -
//
// Diese State Machine läuft zum Joggen.
//
//*********************************************************************
// static void McycleJogStateMachine(uint8_t ubSignal)
//{
//    return;
//}

//*********************************************************************
//
//  Funktion    : void McycleOszillate1Statemachine( ubSignal);
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines Oszi1 Zyklus.
//
//*********************************************************************
static void McycleOszillate1Statemachine(uint8_t ubSignal)
{
    if (ubSignal == MC_SIGNAL_OSC_STOP)
    {
        mHS2_CLR_DOUT_L1_DOWN;
        if (!mHS2_GET_DOUT_L2_UP)
        {
            mHS2_SET_DOUT_L2_UP; // Spule Up bestromen
            mHS2_SET_BOOSTREQ_1; // und Schnellerregen
        }
        uwTimer3 = 1000;    // Timeoutcounter vorbelegen 1000 ms Global 1s
        mTIMER_SET_TMR3RUN; // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_OSC1_END);
    }

    if (mHS2_GET_HS2_FLAG_NO_BOOST)
    {
        mHS2_CLR_DOUT_NOERROR;
    }
    else
    {
        mHS2_SET_DOUT_NOERROR;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_OSC1_START:

        mHS2_SET_STATUS1(HS2_STATUS1_OSC_BUSY); // Status

        if (!mHS2_GET_DIN_OT) // Nur in OT starten
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in POS2
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                  // Fehler !
        }

        mHS2_SET_HS2_FLAG_ACK_BUSY;      // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_OSC1); // Status = Oszillieren 1
        mHS2_CLR_DOUT0_VALVES;           // Alle Ventile aus
        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;               // und Schnellerregen
        uwTimer3 = 1000;                   // Timeoutcounter vorbelegen 1000 ms Global 1s
        mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_OSC1_DOWN); // nächster Zustand
        break;

    case MC_CYCLE_OSC1_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_CLR_DOUT_READY;   // Ready nichtmehr ausgeben
            mHS2_SET_DOUT_SCODE_0; // Zylinder nicht in OT
            mHS2_CLR_DOUT_L1_DOWN;
            mHS2_SET_DOUT_L2_UP;             // Spule Up bestromen
            mHS2_SET_BOOSTREQ_1;             // und Schnellerregen
            uwTimer3 = 1000;                 // Timeoutcounter vorbelegen 1000 ms Global 1s
            mTIMER_SET_TMR3RUN;              // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_OSC1_UP); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_OTUT); // Status
            mMC_SET_STATE(MC_STATE_OSC1_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC1_UP:

        if (mHS2_GET_DIN_OT) // OT wieder erreicht?
        {
            mHS2_SET_DOUT_READY;   // Ready ausgeben
            mHS2_CLR_DOUT_SCODE_0; // Zylinder ist in OT
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L2_UP; // Spule Up Stromlos
            mHS2_SET_DOUT_L1_DOWN;
            mHS2_SET_BOOSTREQ_0;               // und Schnellerregen
            uwTimer3 = 1000;                   // Timeoutcounter vorbelegen 1000 ms Global 1s
            mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_OSC1_DOWN); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_OSC1_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC1_END:

        if (mHS2_GET_DIN_OT) // OT wieder erreicht?
        {
            mHS2_CLR_DOUT_SCODE_0; // Zylinder ist in OT
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L1_DOWN;               // Spule Down Stromlos
            mHS2_CLR_DOUT_L2_UP;                 // Spule Up Stromlos
            mHS2_CLR_HS2_FLAG_ACK_BUSY;          // Nein, Zyklus nicht mehr aktiv
            mTIMER_CLR_TMR3RUN;                  // TIMER wieder freigeben
            mMC_SET_STATE(MC_STATE_BASIC_READY); // Zurück
        }

        if (!mTIMER_GET_TMR3RUN && !mHS2_GET_DIN_OT) // Timeout OT nicht erreicht
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_OSC1_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC1_TIMEOUT: // Timeout Behandlung

        // STATUS1 wurde bereits je nach Ursache gesetzt
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;
    }

    return;
}

//*********************************************************************
//
//  Funktion    : void McycleOszillate2Statemachine( ubSignal);
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines Oszi2 Zyklus.
// Es wird nur der DOWN Ausgang bedient DOUT_L1_DOWN
//
//*********************************************************************
static void McycleOszillate2Statemachine(uint8_t ubSignal)
{
    if (ubSignal == MC_SIGNAL_OSC_STOP)
    {
        mHS2_CLR_DOUT_L1_DOWN;
        uwTimer3 = 1000;    // Timeoutcounter vorbelegen 1000 ms Global 1s
        mTIMER_SET_TMR3RUN; // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_OSC2_END);
    }

    if (mHS2_GET_HS2_FLAG_NO_BOOST)
    {
        mHS2_CLR_DOUT_NOERROR;
    }
    else
    {
        mHS2_SET_DOUT_NOERROR;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_OSC2_START:

        mHS2_SET_STATUS1(HS2_STATUS1_OSC_BUSY); // Status

        if (!mHS2_GET_DIN_OT) // Nur in OT starten
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in POS2
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                  // Fehler !
        }

        mHS2_SET_HS2_FLAG_ACK_BUSY;      // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_OSC2); // Status = Oszillieren 1
        mHS2_CLR_DOUT0_VALVES;           // Alle Ventile aus
        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;               // und Schnellerregen
        uwTimer3 = 1000;                   // Timeoutcounter vorbelegen 1000 ms Global 1s
        mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_OSC2_DOWN); // nächster Zustand
        break;

    case MC_CYCLE_OSC2_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_CLR_DOUT_READY;   // Ready nichtmehr ausgeben
            mHS2_SET_DOUT_SCODE_0; // Zylinder nicht in OT
            mHS2_CLR_DOUT_L1_DOWN;
            uwTimer3 = 1000;                 // Timeoutcounter vorbelegen 1000 ms Global 1s
            mTIMER_SET_TMR3RUN;              // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_OSC2_UP); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_OTUT); // Status
            mMC_SET_STATE(MC_STATE_OSC2_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC2_UP:

        if (mHS2_GET_DIN_OT) // OT wieder erreicht?
        {
            mHS2_SET_DOUT_READY;   // Ready ausgeben
            mHS2_CLR_DOUT_SCODE_0; // Zylinder ist in OT
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_SET_DOUT_L1_DOWN;
            mHS2_SET_BOOSTREQ_0;               // und Schnellerregen
            uwTimer3 = 1000;                   // Timeoutcounter vorbelegen 1000 ms Global 1s
            mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_OSC2_DOWN); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_OSC2_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC2_END:

        if (mHS2_GET_DIN_OT) // OT wieder erreicht?
        {
            mHS2_CLR_DOUT_SCODE_0; // Zylinder ist in OT
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L1_DOWN;               // Spule Down Stromlos
            mHS2_CLR_DOUT_L2_UP;                 // Spule Up Stromlos
            mHS2_CLR_HS2_FLAG_ACK_BUSY;          // Nein, Zyklus nicht mehr aktiv
            mTIMER_CLR_TMR3RUN;                  // TIMER wieder freigeben
            mMC_SET_STATE(MC_STATE_BASIC_READY); // Zurück
        }

        if (!mTIMER_GET_TMR3RUN && !mHS2_GET_DIN_OT) // Timeout OT nicht erreicht
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_OSC2_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC2_TIMEOUT: // Timeout Behandlung

        // STATUS1 wurde bereits je nach Ursache gesetzt
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;
    }

    return;
}

//*********************************************************************
//
//  Funktion    : void McycleOszillate3Statemachine( ubSignal);
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines Oszi3 Zyklus.
// Es wird nur der UP Ausgang bedient DOUT_L2_UP
//
//*********************************************************************
static void McycleOszillate3Statemachine(uint8_t ubSignal)
{
    if (ubSignal == MC_SIGNAL_OSC_STOP)
    {
        mHS2_CLR_DOUT_L1_DOWN;
        if (!mHS2_GET_DOUT_L2_UP)
        {
            mHS2_SET_DOUT_L2_UP; // Spule Up bestromen
            mHS2_SET_BOOSTREQ_1; // und Schnellerregen
        }
        uwTimer3 = 1000;    // Timeoutcounter vorbelegen 1000 ms Global 1s
        mTIMER_SET_TMR3RUN; // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_OSC3_END);
    }

    if (mHS2_GET_HS2_FLAG_NO_BOOST)
    {
        mHS2_CLR_DOUT_NOERROR;
    }
    else
    {
        mHS2_SET_DOUT_NOERROR;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_OSC3_START:

        mHS2_SET_STATUS1(HS2_STATUS1_OSC_BUSY); // Status

        if (!mHS2_GET_DIN_OT) // Nur in OT starten
        {
            mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in POS2
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                  // Fehler !
        }

        mHS2_SET_HS2_FLAG_ACK_BUSY;        // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_OSC3);   // Status = Oszillieren 1
        mHS2_CLR_DOUT0_VALVES;             // Alle Ventile aus
        uwTimer3 = 1000;                   // Timeoutcounter vorbelegen 1000 ms Global 1s
        mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_OSC3_DOWN); // nächster Zustand
        break;

    case MC_CYCLE_OSC3_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_CLR_DOUT_READY;             // Ready nichtmehr ausgeben
            mHS2_SET_DOUT_SCODE_0;           // Zylinder nicht in OT
            mHS2_SET_DOUT_L2_UP;             // Spule Up bestromen
            mHS2_SET_BOOSTREQ_1;             // und Schnellerregen
            uwTimer3 = 1000;                 // Timeoutcounter vorbelegen 1000 ms Global 1s
            mTIMER_SET_TMR3RUN;              // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_OSC3_UP); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_OTUT); // Status
            mMC_SET_STATE(MC_STATE_OSC3_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC3_UP:

        if (mHS2_GET_DIN_OT) // OT wieder erreicht?
        {
            mHS2_SET_DOUT_READY;   // Ready ausgeben
            mHS2_CLR_DOUT_SCODE_0; // Zylinder ist in OT
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L2_UP;               // Spule Up Stromlos
            uwTimer3 = 1000;                   // Timeoutcounter vorbelegen 1000 ms Global 1s
            mTIMER_SET_TMR3RUN;                // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_OSC3_DOWN); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_OSC3_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC3_END:

        if (mHS2_GET_DIN_OT) // OT wieder erreicht?
        {
            mHS2_CLR_DOUT_SCODE_0; // Zylinder ist in OT
            mHS2_CLR_DOUT_SCODE_1;
            mHS2_CLR_DOUT_L1_DOWN;               // Spule Down Stromlos
            mHS2_CLR_DOUT_L2_UP;                 // Spule Up Stromlos
            mHS2_CLR_HS2_FLAG_ACK_BUSY;          // Nein, Zyklus nicht mehr aktiv
            mTIMER_CLR_TMR3RUN;                  // TIMER wieder freigeben
            mMC_SET_STATE(MC_STATE_BASIC_READY); // Zurück
        }

        if (!mTIMER_GET_TMR3RUN && !mHS2_GET_DIN_OT) // Timeout OT nicht erreicht
        {
            mHS2_SET_STATUS1(HS2_STATUS1_OSC_TMOUT_UTOT); // Status
            mMC_SET_STATE(MC_STATE_OSC3_TIMEOUT);         // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_OSC3_TIMEOUT: // Timeout Behandlung

        // STATUS1 wurde bereits je nach Ursache gesetzt
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
        break;
    }

    return;
}
/****************** Ende: MCYCLE.C ******************************************/
//
////---------------------------------------------------------------------------
////
//// Modul    : P0047-33.C
//// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
//// Inhalt   : Hauptprogramm
////
//// Datum    : 23.08.05/Hai
////            Version für PIC16F877
////
//// Änderung :
////
////---------------------------------------------------------------------------
// #define P16F877
//
// #define full
// #define selbsttest
//
// #ifdef P16F874
// #include "16F874.h"
// #endif
//
// #ifdef P16F877
// #include "16F877.h"
// #endif
//
// #define CCS_PIC_C 1
//
// #ifdef CCS_PIC_C
// #define HLTYPE_LITTLE_ENDIAN 1 // Variablen: Low-High Byte Folge
// #endif
//
// #include "hltype.h"
//
// #include "version.h"
//
// #include "timer.h"
// #include "mcycle.h"
// #include "hs2.h"
//
// #ifdef selbsttest
// #include "selftest.h"
// #endif
//
// #include "timer.c"
// #include "hs2.c"
// #include "mcycle.c"
//
// #ifdef selbsttest
// #include "selftest.c"
// #endif
//
// #include "init.c"
//
////
//// Compiler-Direktiven ---------------------------------------------
////
// #fuses HS, NOWDT, PROTECT, PUT, NOBROWNOUT, NOLVP
// #use delay(clock = 20000000) // Erlaubt Verwendung von delay()-Funktion
// #reserve 0x6D
// #reserve 0xEB : 0xF0
// #zero_ram // Alle Variablen werden NULL gesetzt

//------------------------------------------------------------------
//
//  Funktion    : void main( void)
//  Parameter   : -
//  Return      : -
//
// Hauptprogramm mit Endlosschleife
//
//------------------------------------------------------------------
// void main_33(void)
//{
//    uint8_t ubSignal;
//    ubSignal = 0;
//
// WarmStart:
//    //    HwInitPic16f874();   // Initialisierung Pic
//    HS2InitVariables();  // Vorbelegen
//    Hs2ReadDINs();       // Dip-Switch lesen
//    HS2InitParameters(); // Für Parameter muß MODE schon eingelesen sein
//
//    // Lebenszeichen
//    if (!ubSignal)
//    {
//        for (ubSignal = 0; ubSignal < 3; ubSignal++)
//        {
//            mHS2_SET_DOUT_READY;
//            Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
//            HAL_Delay(250);
//            mHS2_CLR_DOUT_READY;
//            Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
//            HAL_Delay(250);
//        }
//    }
//
//    mHS2_SET_DOUT_NOERROR; // Bis jetzt kein Fehler ...
//
//    while (1) // Endlosschleife
//    {
//        if (!mHS2_GET_DIN_RUN) // RUN von PLC ?
//            goto WarmStart;
//
//        ubDIN0_OLD = ubParm_DIN0;     // Vorgeschichte für Flankenerkennung
//        Hs2ReadDINs();                // Digitale Eingänge lesen
//        Hs2ReadAIN0();                // Analogwert lesen
//        ubSignal = Hs2GetSignal();    // HW Signal (braucht Flankenerkennung)
//        McycleStateMachine(ubSignal); // Nachricht verarbeiten
//        Hs2WriteDOUTs();              // Digitale Ausgänge schreiben
//        Hs2GenerateBoosterSignal();   // Bearbeitung Boostausgänge
//    }                                 // Endlosschleife
//}

//------------------------------------------------------------------
//
// Modul    : TIMER.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Routienen für Zeitgennerierung
//
// Datum    : 02.07.02/Hai (in Arbeit)
//            Version für PIC16F874
//
// Datum    : 31.07.02/Bra P0047-02
//            Vernünftige Kommentare
//
//------------------------------------------------------------------

//------------------------------------------------------------------
//
//  Funktion    : void timer0_isr( void)
//  Parameter   : -
//  Return      : -
//
// Wird mit 5 kHz durch TIMER0 des PIC aufgerufen.
// 2 Kurzzeittimer 0,2 ms * 8 Bit
// 2 Langzeittimer 1,0 ms * 16 Bit
//
// Aufruf des RS-232 Handlers
//
//------------------------------------------------------------------

// #int_timer0
static void timer0_isr()
{
    uint8_t ubIndex;

//    set_timer0(0x12); // Reload Wert
// enable_interrupts( INT_TIMER0 );    // Und INT wieder freigeben
// Hs2ReadAIN0();                    // Analogwert lesen
#ifdef asy232
    Asy232comHandler(); // Zeichen aus Puffer empfangen / senden
#endif

    if (mTIMER_GET_TMR0RUN) // 1. Kurzzeit-Timer
    {
        if (ubTimer0)           // Läuft ?
            --ubTimer0;         // Ja: zählen
        if (ubTimer0 == 0)      // Abgelaufen ?
            mTIMER_CLR_TMR0RUN; // Ja: Flag löschen
    }

    if (mTIMER_GET_TMR1RUN) // 2. Kurzzeit-Timer, löscht alle BOOSTER
    {
        if (ubTimer1)      // Läuft ?
            --ubTimer1;    // Ja: zählen
        if (ubTimer1 == 0) // Abgelaufen ?
        {
            mTIMER_CLR_TMR1RUN; // Ja: Flag löschen
            Hs2DOut_SetBoost(0, LEVEL_LOW);
            Hs2DOut_SetBoost(1, LEVEL_LOW);
            Hs2DOut_SetBoost(2, LEVEL_LOW);
            Hs2DOut_SetBoost(3, LEVEL_LOW);
        }
    }

    ++ubTimer1msPrescale;        // Vorteiler für Langzeit-Timer: 1 ms
    if (ubTimer1msPrescale >= 5) // Vorteiler = 5
    {
        ubTimer1msPrescale = 0; // Neu aufziehen

        if (mTIMER_GET_TMR2RUN) // 1. Langzeit-Timer
        {
            if (uwTimer2)           // Läuft ?
                --uwTimer2;         // Ja: zählen
            if (uwTimer2 == 0)      // Abgelaufen ?
                mTIMER_CLR_TMR2RUN; // Ja: Flag löschen
        }

        if (mTIMER_GET_TMR3RUN) // 2. Langzeit-Timer
        {
            if (uwTimer3)           // Läuft ?
                --uwTimer3;         // Ja: zählen
            if (uwTimer3 == 0)      // Abgelaufen ?
                mTIMER_CLR_TMR3RUN; // Ja: Flag löschen
        }

        // Hier wird die Überwachung der Maximalanzahl von 80 Boosts auf 2s bearbeitet
        // Der Überprüfungsintervall ist 40ms. Die Queue für die gleitende Messung ist 50 Einträge
        // gross
        // -> 40ms * 50 = 2s. Alle 40ms wird ein neuer Wert in die Queue geschrieben.
        // Die Variable ubBoostsIn2s hält den eigentlichen Mittelwert
        // bei jedem Durchgang wird der Wert vor 2s abgezogen und der neueste Wert aufaddiert.
        // wird die maximale Boostanzahl von 80 Boosts pro 2s überschritten, wird der Booster
        // gesperrt ( min für 40ms ) nach der Unterschreitung des Grenzwertes wieder freigegeben.

        ubQueuePrescale++;

        if (ubQueuePrescale >= 40)
        {
            // Boostereignisse in Queue
            ubBoostQueue[ubQueueIndex] = ubBoostCounter;

            // Index für Eintrag vor 2s berechnen
            ubIndex = ubQueueIndex + 1;
            // Wenn Queuegrösse überschritten zurück auf Anfang
            if (ubIndex == 50)
                ubIndex = 0;

            // Boosts von vor 2s von Mittelwertsvariable abziehen
            ubBoostsIn2s -= ubBoostQueue[ubIndex];
            // Aktuelle Boosts auf Mittelwertsvariable addieren
            ubBoostsIn2s += ubBoostQueue[ubQueueIndex];
            // Zähler der Boosts zurücksetzen
            ubBoostCounter = 0;
            // Neue Queuestelle berechnen
            ubQueueIndex++;

            if (ubQueueIndex == 50)
            {
                ubQueueIndex = 0;
            }
            // Überprüfung ob Boostanzahl überschritten
            if (ubBoostsIn2s >= 80)
            {
                mHS2_SET_HS2_FLAG_NO_BOOST;
            }
            else
            {
                mHS2_CLR_HS2_FLAG_NO_BOOST;
            }
            // Prescaller zurücksetzen.
            ubQueuePrescale = 0;
        }
    }
}

uint8_t GetMajorVersion_P0047_33()
{
    return HS2_FW_VERSION_MAJOR;
}
uint8_t GetMinorVersion_P0047_33()
{
    return HS2_FW_VERSION_MINOR;
}

static uint8_t ubSignal;

void Init_P0047_33()
{
    SwitchXBit_init();
    Hs2DInInit();
    Hs2DOutInit();

    ubSignal = 0;

    // WarmStart:
    //     HwInitPic16f874();   // Initialisierung Pic
    HS2InitVariables();  // Vorbelegen
    Hs2ReadDINs();       // Dip-Switch lesen
    HS2InitParameters(); // Für Parameter muß MODE schon eingelesen sein

    // Lebenszeichen
    if (!ubSignal)
    {
        for (ubSignal = 0; ubSignal < 3; ubSignal++)
        {
            mHS2_SET_DOUT_READY;
            Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
            HAL_Delay(250);
            mHS2_CLR_DOUT_READY;
            Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
            HAL_Delay(250);
        }
    }

    mHS2_SET_DOUT_NOERROR; // Bis jetzt kein Fehler ...
}

void Loop_P0047_33()
{
    if (!mHS2_GET_DIN_RUN) // RUN von PLC ?
        Init_P0047_33();
    //        goto WarmStart;

    ubDIN0_OLD = ubParm_DIN0;     // Vorgeschichte für Flankenerkennung
    Hs2ReadDINs();                // Digitale Eingänge lesen
                                  //    Hs2ReadAIN0();                // Analogwert lesen
    ubSignal = Hs2GetSignal();    // HW Signal (braucht Flankenerkennung)
    McycleStateMachine(ubSignal); // Nachricht verarbeiten
    Hs2WriteDOUTs();              // Digitale Ausgänge schreiben
    Hs2GenerateBoosterSignal();   // Bearbeitung Boostausgänge
}

void Task_P0047_33()
{
    timer0_isr();
}
