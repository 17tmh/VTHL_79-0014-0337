#include "P0047_10.h"
#include <stdbool.h>
#include <stdint.h>
#include "stm32g0xx_hal.h"
#include "Hs2DigitalIn.h"
#include "Hs2DigitalOut.h"
#include "SwitchXBit.h"
#include "Rs232.h"
#include "Adc.h"
#include "main.h"

#define HS2_FW_VERSION_MAJOR 47 // P0047
#define HS2_FW_VERSION_MINOR 10 // -10

uint8_t GetMajorVersion_P0047_10()
{
    return HS2_FW_VERSION_MAJOR;
}
uint8_t GetMinorVersion_P0047_10()
{
    return HS2_FW_VERSION_MINOR;
}

typedef struct __packed ObjDir_t_tag
{
    // Es folgen die Variablen, welche über die Datenleitung zugänglich sind
    uint8_t ubParm_CMD0;    /* 00: Kommando-Code */
    uint8_t ubParm_res01;   /* 01: reserviert   */
    uint8_t ubParm_PARM0;   /* 02: Optionaler Parameter für Kommando */
    uint8_t ubParm_res03;   /* 03: reserviert   */
    uint8_t ubParm_res04;   /* 04: reserviert   */
    uint8_t ubParm_SPC_DAT; /* 05: Special data */
    uint8_t ubParm_MODE;    /* 06: Dil Switch   */
    uint8_t ubParm_FLAG0;   /* 07: FLAG0 Flags */
                            //     FLAG0.0 = Parameter gültig
                            //     FLAG0.1 = HOME valid
                            //		FLAG0.2 = OT Drift Kompensations Zyklus
                            //		FLAG0.3 = H+L Test Mode (Reserved)

    uint8_t  ubParm_STATUS0;    /* 08: Status Code während Zyklusbearbeitung */
    uint8_t  ubParm_STATUS1;    /* 09: Erweiterter Statuscode (z.B.: bei Fehlersituation) */
    uint16_t uwParm_RAMPOS;     /* 0A: Aktuelle Stößelposition (=AIN0 gefiltert) */
    uint8_t  ubParm_DIN0;       /* 0C: Digitale Eingänge */
    uint8_t  ubParm_UTREACHED;  /* 0D: Schaltabstand: PUNCH UT reached */
    uint8_t  ubParm_DOUT0;      /* 0E: Digitale Ausgänge (nur Rücklesen) */
    uint8_t  ubParm_BOOSTREQ;   /* 0F: BOOST Output   */
    uint16_t uwParm_POS1;       /* 10: Position:    Werkzeugwechsel     Low-Byte */
    uint16_t uwParm_POS2;       /* 12: Position:    Startlage bzw. OT       Low-Byte */
    uint16_t uwParm_POS5;       /* 14: Position:    Endlage bzw. UT     Low-Byte */
    uint16_t uwParm_POS6;       /* 16: Position:    Lage für X/Y Freigabe (READY)   Low-Bye */
    uint8_t  ubParm_TIME2;      /* 18: Zeit:    Verweilzeit in UT (für Umformung) */
    uint8_t  ubParm_PARM_BOOST; /* 19: Boost Time in ms */
    uint8_t  ubParm_PARM_OT1;   /* 1A: Schaltabstand (Incremente) für PUNCH (def.: 40) */
    uint8_t  ubParm_PARM_UT1;   /* 1B: Schaltabstand (Incremente) für PUNCH (def.: 40) */
    uint8_t  ubParm_PARM_OT2;   /* 1C: Schaltabstand (Incremente) für FORM  (def.:  4) */
    uint8_t  ubParm_PARM_UT2;   /* 1D: Schaltabstand (Incremente) für FORM  (def.:  4) */
    uint16_t uwParm_POS_OT;     /* 1E: Wirksamer OT  */
    // Ende der Variablen, welche über die Datenleitung zugänglich sind
} ObjDir_t;

static ObjDir_t objDir;

static uint8_t ubDIN0_OLD;     // Vorgänger für Flankenerkennung
static uint8_t ubHS2Flags = 0; // HS2Flags.0 = ACK_BUSY
                               // HS2Flags.1 = OTTIMER
                               // HS2Flags.2 = PUNCHREQ
                               // HS2Flags.3 = FORMREQ
                               // HS2Flags.4 = SEEKFINISH
                               // HS2Flags.5 = OTCORR
                               // HS2Flags.6 = WHEELREQ

static uint8_t ubHS2Flags2 = 0; // HS2Flags2.0 = SEEKPOS1REQ
                                // HS2Flags2.1 = SEEKPOS2REQ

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

#define HS2_STATUS1_PUNCH_BUSY     10 // PUNCH
#define HS2_STATUS1_PUNCH_TMOUT_UT 11
#define HS2_STATUS1_PUNCH_TMOUT_OT 12
#define HS2_STATUS1_PUNCH_NOUT     13
#define HS2_STATUS1_PUNCH_OK       19

#define HS2_STATUS1_FORM_BUSY     20 // FORM
#define HS2_STATUS1_FORM_TMOUT_UT 21
#define HS2_STATUS1_FORM_TMOUT_OT 22
#define HS2_STATUS1_FORM_OK       29

#define HS2_STATUS1_HOME_BUSY     30 // HOME
#define HS2_STATUS1_HOME_TMOUT_OT 31 // HOME
#define HS2_STATUS1_HOME_TMOUT_UT 32 // HOME
#define HS2_STATUS1_HOME_OK       39

#define HS2_STATUS1_SEEK_BUSY     40 // SEEK
#define HS2_STATUS1_SEEK_TMOUT_UT 41 // SEEK
#define HS2_STATUS1_SEEK_TMOUT_OT 42 // SEEK
#define HS2_STATUS1_SEEK_OK       49

#define HS2_STATUS1_WHEEL_BUSY     50
#define HS2_STATUS1_WHEEL_TMOUT_UT 51
#define HS2_STATUS1_WHEEL_TMOUT_OT 52
#define HS2_STATUS1_WHEEL_OK       59

#define HS2_BOOST_REQ0 0x01
#define HS2_BOOST_REQ1 0x02
#define HS2_BOOST_REQ2 0x04
#define HS2_BOOST_REQ3 0x08

#define HS2_ACK_ERROR       0x80
#define HS2_ACK_BUSY        0xFF
#define HS2_REQ_WRITE_1BYTE 0x2F
#define HS2_REQ_READ        0x40
#define HS2_ACK_WRITE       0x60
#define HS2_ACK_RD1BYTE     0x4F

#define HS2_MAX_OBJECTS 0x1F

#define mHS2_GET_FLAG0_PARMOK  (objDir.ubParm_FLAG0 & 0x01)
#define mHS2_SET_FLAG0_PARMOK  (objDir.ubParm_FLAG0 |= 0x01)
#define mHS2_CLR_FLAG0_PARMOK  (objDir.ubParm_FLAG0 &= ~0x01)
#define mHS2_GET_FLAG0_HOMEOK  (objDir.ubParm_FLAG0 & 0x02)
#define mHS2_SET_FLAG0_HOMEOK  (objDir.ubParm_FLAG0 |= 0x02)
#define mHS2_CLR_FLAG0_HOMEOK  (objDir.ubParm_FLAG0 &= ~0x02)
#define mHS2_GET_FLAG0_RESERVE (objDir.ubParm_FLAG0 & 0x04)
#define mHS2_SET_FLAG0_RESERVE (objDir.ubParm_FLAG0 |= 0x04)
#define mHS2_CLR_FLAG0_RESERVE (objDir.ubParm_FLAG0 &= ~0x04)
#define mHS2_GET_FLAG0_HLTEST  (objDir.ubParm_FLAG0 & 0x08)
#define mHS2_SET_FLAG0_HLTEST  (objDir.ubParm_FLAG0 |= 0x08)
#define mHS2_CLR_FLAG0_HLTEST  (objDir.ubParm_FLAG0 &= ~0x08)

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
#define mHS2_GET_HS2_FLAG_WHEELREQ   (ubHS2Flags & 0x40)
#define mHS2_SET_HS2_FLAG_WHEELREQ   (ubHS2Flags |= 0x40)
#define mHS2_CLR_HS2_FLAG_WHEELREQ   (ubHS2Flags &= ~0x40)

#define mHS2_GET_HS2_FLAG_SEEKPOS1REQ (ubHS2Flags2 & 0x01)
#define mHS2_SET_HS2_FLAG_SEEKPOS1REQ (ubHS2Flags2 |= 0x01)
#define mHS2_CLR_HS2_FLAG_SEEKPOS1REQ (ubHS2Flags2 &= ~0x01)
#define mHS2_GET_HS2_FLAG_SEEKPOS2REQ (ubHS2Flags2 & 0x02)
#define mHS2_SET_HS2_FLAG_SEEKPOS2REQ (ubHS2Flags2 |= 0x02)
#define mHS2_CLR_HS2_FLAG_SEEKPOS2REQ (ubHS2Flags2 &= ~0x02)

#define HS2_CMD_RESET     0x00
#define HS2_CMD_HOME      0x01
#define HS2_CMD_SEEK      0x02
#define HS2_CMD_PUNCH     0x03
#define HS2_CMD_FORM      0x04
#define HS2_CMD_WHEEL     0x05
#define HS2_CMD_JOG       0x06
#define HS2_CMD_GETDA     0x10
#define HS2_CMD_LOCK      0x11
#define HS2_CMD_UNLOCK    0x12
#define HS2_CMD_WHEEL_ON  0x13
#define HS2_CMD_WHEEL_OFF 0x14

#define HS2_CMD_GETDA_FWREV_MIN 0
#define HS2_CMD_GETDA_FWREV_MAJ 1

#define HS2_MODE_0  0x00
#define HS2_MODE_1  0x01
#define HS2_MODE_2  0x02
#define HS2_MODE_14 0x0E
#define HS2_MODE_15 0x0F

#define HS2_REFPOS1 180
#define HS2_REFPOS2 200

#define mHS2_SET_DOUT_F_DOWN  (objDir.ubParm_DOUT0 |= 0x01)
#define mHS2_CLR_DOUT_F_DOWN  (objDir.ubParm_DOUT0 &= ~0x01)
#define mHS2_SET_DOUT_F_UP    (objDir.ubParm_DOUT0 |= 0x02)
#define mHS2_CLR_DOUT_F_UP    (objDir.ubParm_DOUT0 &= ~0x02)
#define mHS2_SET_DOUT_S_DOWN  (objDir.ubParm_DOUT0 |= 0x04)
#define mHS2_CLR_DOUT_S_DOWN  (objDir.ubParm_DOUT0 &= ~0x04)
#define mHS2_SET_DOUT_S_UP    (objDir.ubParm_DOUT0 |= 0x08)
#define mHS2_CLR_DOUT_S_UP    (objDir.ubParm_DOUT0 &= ~0x08)
#define mHS2_SET_DOUT_DOWN_HP (objDir.ubParm_DOUT0 |= 0x10)
#define mHS2_CLR_DOUT_DOWN_HP (objDir.ubParm_DOUT0 &= ~0x10)
#define mHS2_SET_DOUT_UT      (objDir.ubParm_DOUT0 |= 0x20)
#define mHS2_CLR_DOUT_UT      (objDir.ubParm_DOUT0 &= ~0x20)
#define mHS2_SET_DOUT_READY   (objDir.ubParm_DOUT0 |= 0x40)
#define mHS2_CLR_DOUT_READY   (objDir.ubParm_DOUT0 &= ~0x40)
#define mHS2_SET_DOUT_NOERROR (objDir.ubParm_DOUT0 |= 0x80)
#define mHS2_CLR_DOUT_NOERROR (objDir.ubParm_DOUT0 &= ~0x80)

#define mHS2_CLR_DOUT0_ALL (objDir.ubParm_DOUT0 = 0x00)
#define mHS2_CLR_DOUT0_VALVES                                                                      \
    mHS2_CLR_DOUT_F_DOWN;                                                                          \
    mHS2_CLR_DOUT_F_UP;                                                                            \
    mHS2_CLR_DOUT_S_DOWN;                                                                          \
    mHS2_CLR_DOUT_S_UP;                                                                            \
    mHS2_CLR_DOUT_DOWN_HP

#define mHS2_SET_ENABLE_BOOSTER (Hs2DOut_BoostEnable())
#define mHS2_CLR_ENABLE_BOOSTER (Hs2DOut_BoostDisable())

#define mHS2_GET_BOOSTREQ_0 (objDir.ubParm_BOOSTREQ & 0x01)
#define mHS2_SET_BOOSTREQ_0 (objDir.ubParm_BOOSTREQ |= 0x01)
#define mHS2_CLR_BOOSTREQ_0 (objDir.ubParm_BOOSTREQ &= ~0x01)

#define mHS2_GET_BOOSTREQ_1 (objDir.ubParm_BOOSTREQ & 0x02)
#define mHS2_SET_BOOSTREQ_1 (objDir.ubParm_BOOSTREQ |= 0x02)
#define mHS2_CLR_BOOSTREQ_1 (objDir.ubParm_BOOSTREQ &= ~0x02)

#define mHS2_GET_BOOSTREQ_2 (objDir.ubParm_BOOSTREQ & 0x04)
#define mHS2_SET_BOOSTREQ_2 (objDir.ubParm_BOOSTREQ |= 0x04)
#define mHS2_CLR_BOOSTREQ_2 (objDir.ubParm_BOOSTREQ &= ~0x04)

#define mHS2_GET_BOOSTREQ_3 (objDir.ubParm_BOOSTREQ & 0x08)
#define mHS2_SET_BOOSTREQ_3 (objDir.ubParm_BOOSTREQ |= 0x08)
#define mHS2_CLR_BOOSTREQ_3 (objDir.ubParm_BOOSTREQ &= ~0x08)

#define mHS2_GET_DIN_RUN    (objDir.ubParm_DIN0 & 0x01)
#define mHS2_GET_DIN_UDSEL  (objDir.ubParm_DIN0 & 0x02)
#define mHS2_GET_DIN_START1 (objDir.ubParm_DIN0 & 0x04)
#define mHS2_GET_DIN_START2 (objDir.ubParm_DIN0 & 0x08)

#define mHS2_GET_DIN_UDSEL_OLD  (ubDIN0_OLD & 0x02)   // P0047-01/Bra
#define mHS2_GET_DIN_START1_OLD (ubDIN0_OLD & 0x04)   // P0047-01/Bra
#define mHS2_GET_DIN_START2_OLD (ubDIN0_OLD & 0x08)   // P0047-01/Bra
#define mHS2_CLR_DIN_START2_OLD (ubDIN0_OLD &= ~0x08) // P0047-07/Bra

#define mHS2_SET_STATUS0(x) (objDir.ubParm_STATUS0 = x)
#define mHS2_GET_STATUS0    (objDir.ubParm_STATUS0)
#define mHS2_SET_STATUS1(x) (objDir.ubParm_STATUS1 = x)
#define mHS2_GET_STATUS1    (objDir.ubParm_STATUS1)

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

static uint8_t  ubTimer0;    // for RS2323 timeout
static uint8_t  ubTimer1;    // for finishing boosters
static uint16_t uwTimer2;    // for use in Mcycle
static uint16_t uwTimer3;    // for use in Mcylce
static uint8_t  ubTimerFlag; // ubTimerFlag.0 = TMR0RUN
                             // ubTimerFlag.1 = TMR1RUN
                             // ubTimerFlag.2 = TMR2RUN
                             // ubTimerFlag.3 = TMR3RUN
                             // ubTimerFlag.4..7 = frei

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

#define MC_STATE_WHEEL          ((MC_CYCLE_WHEEL << 8) | MC_CYCLE_WHEEL_START0)
#define MC_STATE_WHEEL_SEEKPOS5 ((MC_CYCLE_WHEEL << 8) | MC_CYCLE_WHEEL_SEEKPOS5)
#define MC_STATE_WHEEL_STAYPOS5 ((MC_CYCLE_WHEEL << 8) | MC_CYCLE_WHEEL_STAYPOS5)
#define MC_STATE_WHEEL_SEEKPOS2 ((MC_CYCLE_WHEEL << 8) | MC_CYCLE_WHEEL_SEEKPOS2)
#define MC_STATE_WHEEL_OT       ((MC_CYCLE_WHEEL << 8) | MC_CYCLE_WHEEL_OT)
#define MC_STATE_WHEEL_TIMEOUT  ((MC_CYCLE_WHEEL << 8) | MC_CYCLE_WHEEL_TIMEOUT)

#define mMC_SET_STATE(x)                                                                           \
    ubMcCycle = (x >> 8);                                                                          \
    ubMcState = (x & 0x0FF);

#define MC_CYCLE_BASIC      0x00 // Grundzustand: kein Arbeitshub aktiv
#define MC_CYCLE_HOME       0x01 // Referenzfahrt
#define MC_CYCLE_SEEK       0x02 // POS1 / POS2 anfahren
#define MC_CYCLE_PUNCH      0x03 // Stanzhub
#define MC_CYCLE_FORM       0x04 // Umformhub
#define MC_CYCLE_JOG        0x05 // Jogbetrieb
#define MC_CYCLE_reserviert 0x06 // reserve
#define MC_CYCLE_WHEEL      0x13 // Wheel Tool Cycle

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

#define MC_CYCLE_FORM_START0      0x00 // Dies sind nur Platzhalter, ist noch nicht durchdacht.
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

#define MC_CYCLE_WHEEL_START0   0x00
#define MC_CYCLE_WHEEL_SEEKPOS5 0x01
#define MC_CYCLE_WHEEL_STAYPOS5 0x02
#define MC_CYCLE_WHEEL_SEEKPOS2 0x03
#define MC_CYCLE_WHEEL_OT       0x04
#define MC_CYCLE_WHEEL_TIMEOUT  0x05

#define MC_SIGNAL_NOP          1
#define MC_SIGNAL_RESET        2
#define MC_SIGNAL_LOCK         3
#define MC_SIGNAL_UNLOCK       4
#define MC_SIGNAL_HOME         5
#define MC_SIGNAL_SEEK_UD_POS1 6
#define MC_SIGNAL_SEEK_UD_POS2 7

#define MC_SIGNAL_PUNCH 10
#define MC_SIGNAL_FORM  20

#define MC_SIGNAL_JOG_START 30
#define MC_SIGNAL_JOG_STOP  31
#define MC_SIGNAL_JOG_S_UP  32
#define MC_SIGNAL_JOG_S_DN  33

#define MC_SIGNAL_WHEEL_ON  40
#define MC_SIGNAL_WHEEL_OFF 41

static void McycleStateMachine(uint8_t ubSignal); // Nur diese Funktion wird von main aufgerufen
static void McycleBasicStateMachine(uint8_t ubSignal); // Grundzustand
static void McyclePunchStateMachine(uint8_t ubSignal); // Stanzhub
static void McycleFormStateMachine(uint8_t ubSignal);  // Umformhub
static void McycleWheelStateMachine(uint8_t ubSignal); // Wheel-Hub
static void McycleHomeStateMachine(uint8_t ubSignal);  // Home
static void McycleSeekStateMachine(uint8_t ubSignal);  // Position anfahren
static void McycleJogStateMachine(uint8_t ubSignal);   // Joggen

static void    HS2InitVariables();
static uint8_t Hs2MessageHandler(uint8_t ubFlag);
static uint8_t Hs2WriteData();
static uint8_t Hs2ReadData();
static void    Hs2GenerateBoosterSignal();
static void    Hs2ReadDINs();
static void    Hs2WriteDOUTs();
static void    Hs2ReadAIN0();
static uint8_t Hs2GetSignal();
static uint8_t HS2ParameterCheck();
static void    HS2ParmSet1();
static void    HS2ParmSet2();
static void    HS2ParmSet3();

#define ASY_BAUD_1200_8_20MHZ  0
#define ASY_BAUD_9600_8_20MHZ  1
#define ASY_BAUD_19200_8_20MHZ 2
#define ASY_BAUD_38400_8_20MHZ 3

#define ASY232_RECEIVED_4BYTE 0
#define ASY232_TIMEOUT        1
#define ASY232_OVERRUN        2

#define mASY232_SET_INDEX_COM(x) (ubComCtrl = (ubComCtrl & 0xF0) | (0x0F & x))
#define mASY232_SET_RX_FLAG      (ubComCtrl |= 0x10)
#define mASY232_SET_TX_FLAG      (ubComCtrl |= 0x20)
#define mASY232_SET_ERR_COM_FLAG (ubComCtrl |= 0x40)
// #define mASY232_SET_RX_COMP_FLAG    ( ubComCtrl |=  0x80 )	// Beudeutung unklar, nicht
// verwendet ?!

#define mASY232_GET_INDEX_COM    (ubComCtrl & 0x0F)
#define mASY232_GET_RX_FLAG      (ubComCtrl & 0x10)
#define mASY232_GET_TX_FLAG      (ubComCtrl & 0x20)
#define mASY232_GET_ERR_COM_FLAG (ubComCtrl & 0x40)
// #define mASY232_GET_RX_COMP_FLAG    ( ubComCtrl  &  0x80 )

#define mASY232_CLR_INDEX_COM    (ubComCtrl &= ~0x0F)
#define mASY232_CLR_RX_FLAG      (ubComCtrl &= ~0x10)
#define mASY232_CLR_TX_FLAG      (ubComCtrl &= ~0x20)
#define mASY232_CLR_ERR_COM_FLAG (ubComCtrl &= ~0x40)
// #define mASY232_CLR_RX_COMP_FLAG    ( ubComCtrl &= ~0x80 )
#define mASY232_CLR_COM_CTRL (ubComCtrl = 0x00)

#define ASY232_PROT_LENGTH 0x04

#define mASY232_AKTIVATE_RX                                                                        \
    spen = 1;                                                                                      \
    oerr = 0;                                                                                      \
    ferr = 0;                                                                                      \
    cren = 1;                                                                                      \
    txen = 0;                                                                                      \
    rcie = 0;                                                                                      \
    rcif = 0

#define mASY232_AKTIVATE_TX                                                                        \
    cren = 0;                                                                                      \
    txen = 1

#define ASY_FLAG_RECEIVE                                                                           \
    ASY_FLAGS, 0;                                                                                  \
    Receive active
#define ASY_FLAG_TRANSMIT                                                                          \
    ASY_FLAGS, 1;                                                                                  \
    Transmit active

static uint8_t ubComBuffer[4]; // Gleichzeitig RX- und TX-Buffer
static uint8_t ubComCtrl;      // Bit[3..0] = Buffer Pointer
                               // Bit 4     = RX mode
                               // Bit 5     = TX mode
                               // Bit 6     = ERROR Flag

static uint8_t Asy232init(uint8_t ubBaudrate);
static uint8_t Asy232comHandler();

static void HS2InitVariables()
{
    ubMcCycle = MC_CYCLE_BASIC; // MCYCLE Variablen Init
    ubMcState = MC_CYCLE_BASIC_LOCKED;

    ubTimer0    = 0;
    ubTimer1    = 0;
    uwTimer2    = 0;
    uwTimer3    = 0;
    ubTimerFlag = 0;

    ubComCtrl = 0; // ASY232 Flags Init

    ubDIN0_OLD = 0; // HS2 Variablen Init

    uint8_t* ubPtr = &objDir.ubParm_CMD0; // 32 Bytes HOST parameter löschen
    uint8_t  ubCnt = 32;
    while (ubCnt--)
    {
        *ubPtr++ = 0;
    }

    mHS2_CLR_ENABLE_BOOSTER;          // Default: aus
    objDir.ubParm_PARM_BOOST = 4 * 5; // Default: 4 ms * 5 kHz

    ubDIN0_OLD          = 0;
    objDir.ubParm_DOUT0 = 0;
    ubHS2Flags          = 0;
}

static void HS2InitParameters()
{
    mHS2_CLR_ENABLE_BOOSTER;          // Hier ausgeschaltet wegen Simulator Eingängen!!!
    objDir.ubParm_PARM_BOOST = 4 * 5; // 4 ms * 5 kHz
    switch (objDir.ubParm_MODE)
    {
    case HS2_MODE_0: // HKL NG10, 20to Zylinder, 100 mm Poti

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_1: // HKL NG10, 20to Zylinder, 50 mm Poti

        HS2ParmSet2();           // Parametersatz Nr. 2
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_2: // HKL NG10, 30to Zylinder, 50 mm Poti

        HS2ParmSet3();           // Parametersatz Nr. 3
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_14: // HKL NG10, 20to Zylinder, 100 mm Poti

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_CLR_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        break;

    default:

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_CLR_ENABLE_BOOSTER; // Hier AUSgeschaltet wegen Simulator Eingängen!!!
        break;
    }

    ubDIN0_OLD          = 0;
    objDir.ubParm_DOUT0 = 0;
    ubHS2Flags          = 0;
    return;
}

//  Parametersatz Nr. 1 wird aktiviert
//
//	Meßsystem: 100 % Hub = 100 mm
//  Faktor X = 100mm/4095 = 0.0244mm per analog bit
static void HS2ParmSet1()
{
    objDir.ubParm_PARM_OT1  = 64; // 1,6 mm
    objDir.ubParm_PARM_UT1  = 84; // 2,0 mm
    objDir.ubParm_PARM_OT2  = 26; // 0,6 mm
    objDir.ubParm_PARM_UT2  = 18; // 0,4 mm
    objDir.ubParm_UTREACHED = 60; // 1,0 mm = PARM_UT1 * 3/4  P0047-04/Bra

    objDir.uwParm_POS1  = 120; //  3 mm unter Anschlag
    objDir.uwParm_POS2  = 200; //  5 mm unter Anschlag
    objDir.uwParm_POS5  = 400; // 10 mm unter Anschlag
    objDir.uwParm_POS6  = 240; //  6 mm unter Anschlag
    objDir.ubParm_TIME2 = 100; // 100 ms
}

//  Parametersatz Nr. 2 wird aktiviert
//
//	Meßsystem: 100 % Hub = 50 mm für 20t Antrieb
//  Faktor Y = 50mm/4095 = 0.0122mm per analog bit
static void HS2ParmSet2()
{
    objDir.ubParm_PARM_OT1  = 131; // 1,6 mm
    objDir.ubParm_PARM_UT1  = 164; // 2,0 mm
    objDir.ubParm_PARM_OT2  = 49;  // 0,6 mm
    objDir.ubParm_PARM_UT2  = 33;  // 0,4 mm
    objDir.ubParm_UTREACHED = 120; // 1,0 mm = PARM_UT1 * 3/4  P0047-04/Bra

    objDir.uwParm_POS1  = 240; //  3 mm unter Anschlag
    objDir.uwParm_POS2  = 400; //  5 mm unter Anschlag
    objDir.uwParm_POS5  = 800; // 10 mm unter Anschlag
    objDir.uwParm_POS6  = 480; //  6 mm unter Anschlag
    objDir.ubParm_TIME2 = 100; // 100 ms
}

//  Parametersatz Nr. 3 wird aktiviert
//
//	Meßsystem: 100 % Hub = 50 mm für 30t Antrieb
//  Faktor Y = 50mm/4095 = 0.0122mm per analog bit
static void HS2ParmSet3()
{
    objDir.ubParm_PARM_OT1  = 90;  // 1,1 mm
    objDir.ubParm_PARM_UT1  = 123; // 1,5 mm
    objDir.ubParm_PARM_OT2  = 49;  // 0,6 mm
    objDir.ubParm_PARM_UT2  = 33;  // 0,4 mm
    objDir.ubParm_UTREACHED = 90;  // 1,1 mm = PARM_UT1 * 3/4  P0047-04/Bra

    objDir.uwParm_POS1  = 240; //  3 mm unter Anschlag
    objDir.uwParm_POS2  = 400; //  5 mm unter Anschlag
    objDir.uwParm_POS5  = 800; // 10 mm unter Anschlag
    objDir.uwParm_POS6  = 480; //  6 mm unter Anschlag
    objDir.ubParm_TIME2 = 100; // 100 ms
}

//  Parameter   : Zustand, 0 für normale Abarbeitung
//  Return      : Signal
static uint8_t Hs2MessageHandler(uint8_t ubFlag)
{
    static uint8_t ubState = 0;
    uint8_t        ubSignal;

    if (ubFlag == 1) // P0047-03: Initialisierung
        ubState = 0;

    ubSignal = MC_SIGNAL_NOP; // Vorbelegen

    switch (ubState) // Zustandsautomat für Message-Puffer
    {
    case HS2_MSG_INIT: // Empfang aktivieren

        mASY232_CLR_COM_CTRL;
        mASY232_SET_RX_FLAG;
        ubState = HS2_MSG_WAIT_REC;
        break;

    case HS2_MSG_WAIT_REC: // Auf RX Telegramm (4 Bytes) warten

        if (!mASY232_GET_RX_FLAG && !mASY232_GET_ERR_COM_FLAG)
            ubState = HS2_MSG_CHK_DATA;

        if (mASY232_GET_ERR_COM_FLAG)
            ubState = HS2_MSG_INIT;
        break;

    case HS2_MSG_CHK_DATA: // RX Telegramm Checksum prüfen

        if ((ubComBuffer[0] ^ ubComBuffer[1] ^ ubComBuffer[2]) == ubComBuffer[3])
            ubState = HS2_MSG_PROCESS_DATA;
        else
            ubState = HS2_MSG_DATA_ERROR;

        break;

    case HS2_MSG_DATA_ERROR: // RX Telegramm mit falscher Checksum erhalten

        ubComBuffer[0] = HS2_ACK_ERROR;
        ubState        = HS2_MSG_TX_ACK;
        break;

    case HS2_MSG_PROCESS_DATA: // Gültiges TX Telegramm verarbeiten

        switch (ubComBuffer[0]) // Byte 0: ist der Command Request
        {
        case HS2_REQ_WRITE_1BYTE: // Schreibe 1 Byte

            // Bei aktivem zyklus werden nur Kommandos zugelassen
            //
            if (mHS2_GET_HS2_FLAG_ACK_BUSY && (ubComBuffer[1] > 0x02))
            {
                ubComBuffer[0] = HS2_ACK_BUSY; // Zugriff auf Variablen Zurückweisen
                ubState        = HS2_MSG_TX_ACK;
                break;
            }

            if (!Hs2WriteData()) // Schreiben ausführen
            {
                if (HS2ParameterCheck() == 0) // Wurden Parameter geändert ?
                    mHS2_SET_FLAG0_PARMOK;    // Parameter o.k.
                else
                    mHS2_CLR_FLAG0_PARMOK; // Parameter nicht o.k.

                if (ubComBuffer[1] == 0x00) // Kommando wird ausgelöst ?
                {
                    switch (ubComBuffer[2]) // CMD0 Kommando auswerten
                    {
                    case HS2_CMD_RESET: // Kommando: RESET

                        ubSignal = MC_SIGNAL_RESET;
                        break;

                    case HS2_CMD_HOME: // Kommando: HOME

                        ubSignal = MC_SIGNAL_HOME;
                        break;

                    case HS2_CMD_SEEK: // Kommando: SEEK

                        if (objDir.ubParm_PARM0 == 0)
                            ubSignal = MC_SIGNAL_SEEK_UD_POS1;
                        else if (objDir.ubParm_PARM0 == 1)
                            ubSignal = MC_SIGNAL_SEEK_UD_POS2;
                        else
                            ubSignal = MC_SIGNAL_NOP; // Fehlerbehandlung ???
                        break;

                    case HS2_CMD_PUNCH: // Kommando: PUNCH

                        ubSignal = MC_SIGNAL_PUNCH;
                        break;

                    case HS2_CMD_FORM: // Kommando: FORM

                        ubSignal = MC_SIGNAL_FORM;
                        break;

                    case HS2_CMD_WHEEL_ON: // Kommando: WHEEL ON

                        ubSignal = MC_SIGNAL_WHEEL_ON;
                        break;

                    case HS2_CMD_WHEEL_OFF: // Kommando: WHEEL OFF

                        ubSignal = MC_SIGNAL_WHEEL_OFF;
                        break;

                    case HS2_CMD_JOG: // Kommando: JOG

                        if (objDir.ubParm_PARM0 == 0)
                            ubSignal = MC_SIGNAL_JOG_STOP;
                        else if (objDir.ubParm_PARM0 == 1)
                            ubSignal = MC_SIGNAL_JOG_START;
                        else
                            ubSignal = MC_SIGNAL_NOP; // Fehlerbehandlung ???

                        break;

                    case HS2_CMD_GETDA: // Get Special Data

                        switch (objDir.ubParm_PARM0) // Welche Special Data ?
                        {
                        case HS2_CMD_GETDA_FWREV_MIN: // FW Revision low Byte

                            objDir.ubParm_SPC_DAT = HS2_FW_VERSION_MINOR;
                            break;

                        case HS2_CMD_GETDA_FWREV_MAJ: // FW Revision high Byte

                            objDir.ubParm_SPC_DAT = HS2_FW_VERSION_MAJOR;
                            break;

                        default: // Ungültige Anfrage !

                            ubComBuffer[0] = HS2_ACK_ERROR;
                            ubState        = HS2_MSG_TX_ACK;
                            break;
                        }
                        break;

                    default: // Unbekanntes Kommando

                        ubComBuffer[0] = HS2_ACK_ERROR;
                        ubState        = HS2_MSG_TX_ACK;
                        ubSignal       = MC_SIGNAL_NOP; // Ignorieren, Fehlerbehandlung ???
                        break;
                    }
                }
                ubComBuffer[0] = HS2_ACK_WRITE;
                ubState        = HS2_MSG_TX_ACK;
            }
            else
            {
                ubState = HS2_MSG_DATA_ERROR; // Falsche Datengröße/Konsistenz
            }

            break;

        case HS2_REQ_READ:

            if (!Hs2ReadData()) // Leseoperation durchführen
            {
                ubComBuffer[0] = HS2_ACK_RD1BYTE; // Ergebnis 'raus
                ubState        = HS2_MSG_TX_ACK;
            }
            else
            {
                ubState = HS2_MSG_DATA_ERROR; // Fehlgeschlagen
            }
            break;

        default:

            ubState = HS2_MSG_DATA_ERROR; // Unbekannter Command Request !!!
            break;
        }
        break;

    case HS2_MSG_TX_ACK: // Sendetelegramm vorbereiten

        ubComBuffer[3] = (ubComBuffer[0] ^ ubComBuffer[1] ^ ubComBuffer[2]);
        mASY232_SET_INDEX_COM(4);
        mASY232_SET_TX_FLAG;
        ubState = HS2_MSG_WAIT_TX_ACK_OK;
        break;

    case HS2_MSG_WAIT_TX_ACK_OK: // Warten, bis TX Telegramm draußen ist

        if (!mASY232_GET_TX_FLAG)
            ubState = HS2_MSG_WAIT_REC;

    default:

        break;
    }

    // Reset Behandlung P0047-08
    if (ubSignal == MC_SIGNAL_RESET)
    {
        ubComBuffer[3] = (ubComBuffer[0] ^ ubComBuffer[1] ^ ubComBuffer[2]);
        mASY232_SET_INDEX_COM(4);
        mASY232_SET_TX_FLAG;
        while (mASY232_GET_TX_FLAG) // Warte, bis Telegramm tatsächlich draußen ist
            ;
        ubState = HS2_MSG_WAIT_REC;
    }

    return (ubSignal); // Neues Signal oder NOP
}

//  Parameter   : -
//  Return      : 0 O.K. 1 Adresse wurde nicht gefunden
//
//  Datum in Objectliste eintragen
static uint8_t Hs2WriteData()
{
    if (ubComBuffer[1] > HS2_MAX_OBJECTS)
        return 1;
    *(&objDir.ubParm_CMD0 + ubComBuffer[1]) = ubComBuffer[2];

    return 0;
}

//  Return      : 0 O.K. 1 Adresse wurde nicht gefunden
//
//  Datum aus Objectliste lesen
//
//  08.10.02/Bra:	Lesen von RAMPOS_LO/HI (0x0A/0x0B)
//			Bei Zugriff auf LO Byte wird HI Byte in SPC_DAT abgelegt
//			Zugriff auf HI Byte liest immer SPC_DAT
static uint8_t Hs2ReadData()
{
    if (ubComBuffer[1] > HS2_MAX_OBJECTS)
        return 1;

    ubComBuffer[2] = *(&objDir.ubParm_CMD0 + ubComBuffer[1]); // Normaler READ

    if (ubComBuffer[1] == 0x0A) // Zugriff auf RAMPOS_LO ?
    {
        objDir.ubParm_SPC_DAT =
            (uint8_t)(objDir.uwParm_RAMPOS >> 8); // RAMPOS_HI in SPC_DAT ablegen
    }
    else if (ubComBuffer[1] == 0x0B) // Zugriff auf RAMPOS_HI ?
    {
        ubComBuffer[2] = objDir.ubParm_SPC_DAT; // RAMPOS_HI war vorher in SPC_DAT abgelegt
    }

    return 0;
}

static void Hs2ReadDINs()
{
    // Dil-Switch einlesen
    objDir.ubParm_MODE = SwitchXBit_getValue(4);

    // DINs einlesen
    Hs2DInUpdate();

    if (Hs2DIn_IsHigh(0))
        (objDir.ubParm_DIN0 |= 0x01);
    else
        (objDir.ubParm_DIN0 &= ~0x01);

    if (Hs2DIn_IsHigh(1))
        (objDir.ubParm_DIN0 |= 0x02);
    else
        (objDir.ubParm_DIN0 &= ~0x02);

    if (Hs2DIn_IsHigh(2))
        (objDir.ubParm_DIN0 |= 0x04);
    else
        (objDir.ubParm_DIN0 &= ~0x04);

    if (Hs2DIn_IsHigh(3))
        (objDir.ubParm_DIN0 |= 0x08);
    else
        (objDir.ubParm_DIN0 &= ~0x08);

    if (Hs2DIn_IsHigh(4))
        (objDir.ubParm_DIN0 |= 0x10);
    else
        (objDir.ubParm_DIN0 &= ~0x10);

    if (Hs2DIn_IsHigh(5))
        (objDir.ubParm_DIN0 |= 0x20);
    else
        (objDir.ubParm_DIN0 &= ~0x20);
}

static void Hs2WriteDOUTs()
{
    //    disable_interrupts(GLOBAL); // P0047-01/Bra

    if (objDir.ubParm_DOUT0 & 0x01)
        Hs2DOut_SetOutput(0, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(0, LEVEL_LOW);

    if (objDir.ubParm_DOUT0 & 0x02)
        Hs2DOut_SetOutput(1, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(1, LEVEL_LOW);

    if (objDir.ubParm_DOUT0 & 0x04)
        Hs2DOut_SetOutput(2, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(2, LEVEL_LOW);

    if (objDir.ubParm_DOUT0 & 0x08)
        Hs2DOut_SetOutput(3, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(3, LEVEL_LOW);

    if (objDir.ubParm_DOUT0 & 0x10)
        Hs2DOut_SetOutput(4, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(4, LEVEL_LOW);

    if (objDir.ubParm_DOUT0 & 0x20)
        Hs2DOut_SetOutput(5, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(5, LEVEL_LOW);

    if (objDir.ubParm_DOUT0 & 0x40)
        Hs2DOut_SetOutput(6, LEVEL_HIGH);
    else
        Hs2DOut_SetOutput(6, LEVEL_LOW);

    if (objDir.ubParm_DOUT0 & 0x80)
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
static void Hs2ReadAIN0()
{
    static uint16_t uwBuf[4];

    //     if (!adgo) // Wandlung beendet ?
    //     {
    uwBuf[3] = uwBuf[2]; // FIFO buffer - the hard way
    uwBuf[2] = uwBuf[1]; // ohne Pointer oder Zeiger
    uwBuf[1] = uwBuf[0];
    //         uwBuf[0] = ((uint16_t)ADRESH) << 8;
    //         uwBuf[0] += (uint16_t)ADRESL;
    //    uwBuf[0] = Adc_getValue();
    uwBuf[0] = adc_get_ain0();
    //         adgo = 1;                                                  // Nächste Wandlung
    adc_run();
    //         starten
    objDir.uwParm_RAMPOS = uwBuf[0] + uwBuf[1] + uwBuf[2] + uwBuf[3]; // Gleitender Mittelwert
    //     }
}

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

static uint8_t Hs2GetSignal()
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

        if (mHS2_GET_HS2_FLAG_FORMREQ      // FORM-req Während SEEK
            || (mHS2_GET_HS2_FLAG_WHEELREQ // WHEEL-req Während SEEK
                && mHS2_GET_DIN_START2)    // .. und steht noch an ?
        )
        {
            mHS2_CLR_DIN_START2_OLD; // Somit wird START2 als Flanke erkannt,
                                     // falls es noch ansteht
        }
    }

    if (mHS2_GET_DIN_START1 && mHS2_GET_DIN_START2) // Hi auf START1 + START2
        return (MC_SIGNAL_NOP);                     // Ungültig

    if (mHS2_GET_HS2_FLAG_SEEKPOS2REQ &&
        mHS2_GET_DIN_UDSEL) // SEEKPOS2 wurde angefordert und steht noch an
        ubSig = MC_SIGNAL_SEEK_UD_POS2;

    if (mHS2_GET_DIN_UDSEL && !mHS2_GET_DIN_UDSEL_OLD) // Lo-Hi auf UDSEL
    {
        ubSig = MC_SIGNAL_SEEK_UD_POS2;
        mHS2_SET_HS2_FLAG_SEEKPOS2REQ;
    }

    if (mHS2_GET_HS2_FLAG_SEEKPOS1REQ &&
        !mHS2_GET_DIN_UDSEL) // SEEKPOS1 wurde angefordert und steht noch an
        ubSig = MC_SIGNAL_SEEK_UD_POS1;

    if (!mHS2_GET_DIN_UDSEL && mHS2_GET_DIN_UDSEL_OLD) // Hi-Lo auf UDSEL
    {
        ubSig = MC_SIGNAL_SEEK_UD_POS1;
        mHS2_SET_HS2_FLAG_SEEKPOS1REQ;
    }

    if (mHS2_GET_DIN_START1 && !mHS2_GET_DIN_START1_OLD) // Punch
    {
        ubSig = MC_SIGNAL_PUNCH;    // Cylce Type 0: Punch
        mHS2_SET_HS2_FLAG_PUNCHREQ; // Request speichern
    }

    if (mHS2_GET_DIN_START2 && !mHS2_GET_DIN_START2_OLD) // Lo-Hi auf START2
    {
        // P0047-07: WHEEL Mode für TIME2 (in UT) = 0

        if (objDir.ubParm_TIME2 == 0) // objDir.ubParm_TIME2 == 0 --> WHEEL
        {
            ubSig = MC_SIGNAL_WHEEL_ON; // Cylce Type : WHEEL
            mHS2_SET_HS2_FLAG_WHEELREQ; // Request speichern
        }
        else // objDir.ubParm_TIME2 >= 0 --> FORM
        {
            ubSig = MC_SIGNAL_FORM;    // Cylce Type : FORM
            mHS2_SET_HS2_FLAG_FORMREQ; // Request speichern
        }
    }

    if (!mHS2_GET_DIN_START2 && mHS2_GET_DIN_START2_OLD) // Hi-Lo auf START2
    {
        // P0047-07: WHEEL Mode für TIME2 (in UT) = 0

        if (objDir.ubParm_TIME2 == 0) // objDir.ubParm_TIME2 == 0 --> WHEEL
        {
            ubSig = MC_SIGNAL_WHEEL_OFF; // Cylce Type : WHEEL
            mHS2_CLR_HS2_FLAG_WHEELREQ;  // Request speichern
        }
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
static void Hs2GenerateBoosterSignal()
{
    //    disable_interrupts(GLOBAL); // P0047-01/Bra

    if (!mTIMER_GET_TMR1RUN && objDir.ubParm_BOOSTREQ)
    {
        switch (objDir.ubParm_BOOSTREQ)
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
            objDir.ubParm_BOOSTREQ = 0; // Ungültiger Request -> alle löschen
            break;
        }

        Hs2DOutUpdate();
        ubTimer1 = objDir.ubParm_PARM_BOOST;
        mTIMER_SET_TMR1RUN;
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
//
// 15.10.03/Bra
//
// OT2 - OT1    min. 2 mm
// UT - OT2     min. 3 mm
// READY - OT2  min. 1 mm
// UT - READY   min. 1,5 mm
//
//
//--------------------------------------------------------------------------------
static uint8_t HS2ParameterCheck()
{
    if (objDir.uwParm_POS1 == 0 || objDir.uwParm_POS1 >= 4096)
        return (1);
    if (objDir.uwParm_POS2 == 0 || objDir.uwParm_POS2 >= 4096)
        return (1);
    if (objDir.uwParm_POS5 == 0 || objDir.uwParm_POS5 >= 4096)
        return (1);
    if (objDir.uwParm_POS6 == 0 || objDir.uwParm_POS6 >= 4096)
        return (1);
    if (objDir.ubParm_PARM_OT1 == 0)
        return (1);
    if (objDir.ubParm_PARM_OT2 == 0)
        return (1);
    if (objDir.ubParm_PARM_UT1 == 0)
        return (1);
    if (objDir.ubParm_PARM_UT2 == 0)
        return (1);

    switch (objDir.ubParm_MODE)
    {
    case HS2_MODE_1: // HKL, 20to, 50 mm Poti
    case HS2_MODE_2: // HKL, 30to, 50 mm Poti

        if (objDir.uwParm_POS2 - objDir.uwParm_POS1 < 160) // OT2 - OT1: Min 2 mm
            return (1);
        if (objDir.uwParm_POS5 - objDir.uwParm_POS2 < 240) // Hublänge: Min 3 mm
            return (1);
        if (objDir.uwParm_POS6 - objDir.uwParm_POS2 < 80) // Ready: Min 1 mm vor OT
            return (1);
        if (objDir.uwParm_POS5 - objDir.uwParm_POS6 < 120) // Ready: Min 1.5 mm über UT
            return (1);

        break;

    case HS2_MODE_0:  // HKL NG10, 20to Zylinder, 100 mm Poti
    case HS2_MODE_14: // HKL NG10, 20to Zylinder, 100 mm Poti

        if (objDir.uwParm_POS2 - objDir.uwParm_POS1 < 80) // OT2 - OT1: Min 2 mm
            return (1);
        if (objDir.uwParm_POS5 - objDir.uwParm_POS2 < 120) // Hublänge: Min 3 mm
            return (1);
        if (objDir.uwParm_POS6 - objDir.uwParm_POS2 < 40) // Ready: Min 1 mm vor OT
            return (1);
        if (objDir.uwParm_POS5 - objDir.uwParm_POS6 < 60) // Ready: Min 1.5 mm über UT
            return (1);

        break;

    default:

        break;
    }

    return (0);
}

static void timer0_isr()
{
    //    set_timer0(0x12);              // Reload Wert
    //    enable_interrupts(INT_TIMER0); // Und INT wieder freigeben
    // Hs2ReadAIN0();                              // Analogwert lesen
    Asy232comHandler(); // Zeichen aus Puffer empfangen / senden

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
            Hs2DOutUpdate();
        }
    }

    static uint16_t ubTimer1msPrescale = 0;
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
    }
}

//---------------------------------------------------------------------------
//
// Modul        : MCYCLE.C
// Autor        : Bert Brahmer, H+L hydraulic, D71277 Rutesheim
// Inhalt       : State Machines für HS2
//
// Datum        26.02.02/Bra (in Arbeit)
//              Version zum Test der PIC-C Compiler Eigenschaften
//
// Datum:       13.10.03/Bra
//              WHEEL Cycle
//              PUNCH Cycle
//
//---------------------------------------------------------------------------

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

        McycleHomeStateMachine(ubSignal);
        break;

    case MC_CYCLE_SEEK: // SEEK: POS1/2 wird angefahren

        McycleSeekStateMachine(ubSignal);
        break;

    case MC_CYCLE_PUNCH: // PUNCH: Stanzzyklus läuft

        McyclePunchStateMachine(ubSignal);
        break;

    case MC_CYCLE_FORM: // FORM: Prägezyklus läuft

        McycleFormStateMachine(ubSignal);
        break;

    case MC_CYCLE_WHEEL: // WHEEL: WHEEL-Zyklus läuft

        McycleWheelStateMachine(ubSignal);
        break;

    case MC_CYCLE_JOG:

        McycleJogStateMachine(ubSignal);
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
    switch (ubSignal) // Globale Signale
    {
    case MC_SIGNAL_HOME: // HOME geht immer

        mMC_SET_STATE(MC_STATE_HOME);
        break;

    default:

        break;
    } // Ende der globalen Signalverarbeitung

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
        Hs2DOutUpdate();
        break;

    case MC_CYCLE_BASIC_UNLOCKED: // Alles aus

        mHS2_CLR_DOUT0_VALVES;
        Hs2DOut_SetBoost(0, LEVEL_LOW);
        Hs2DOut_SetBoost(1, LEVEL_LOW);
        Hs2DOut_SetBoost(2, LEVEL_LOW);
        Hs2DOut_SetBoost(3, LEVEL_LOW);
        Hs2DOutUpdate();

        if (mHS2_GET_FLAG0_PARMOK) // Unlocked = HOME hat stattgefunden
        {
            mMC_SET_STATE(MC_STATE_BASIC_READY); // Dann bei guten parameter auch READY
        }

        switch (ubSignal)
        {
        case MC_SIGNAL_HOME:

            mMC_SET_STATE(MC_STATE_HOME);
            break;

        case MC_SIGNAL_SEEK_UD_POS1:

            objDir.uwParm_POS_OT = objDir.uwParm_POS1; // Position 1 als OT
            mMC_SET_STATE(MC_STATE_SEEK);              // SEEK starten
            break;

        case MC_SIGNAL_SEEK_UD_POS2:

            objDir.uwParm_POS_OT = objDir.uwParm_POS2; // Position 2 als OT
            mMC_SET_STATE(MC_STATE_SEEK);              // SEEK starten
            break;

        default:
            break;
        }
        break;

    case MC_CYCLE_BASIC_READY: // Signalauswertung wenn ready

        switch (ubSignal)
        {
        case MC_SIGNAL_HOME:

            mMC_SET_STATE(MC_STATE_HOME);
            break;

        case MC_SIGNAL_PUNCH:

            mMC_SET_STATE(MC_STATE_PUNCH); // PUNCH starten
            break;

        case MC_SIGNAL_FORM:

            mMC_SET_STATE(MC_STATE_FORM); // FORM starten
            break;

        case MC_SIGNAL_WHEEL_ON:

            mMC_SET_STATE(MC_STATE_WHEEL); // WHEEL starten
            break;

        case MC_SIGNAL_SEEK_UD_POS1:

            objDir.uwParm_POS_OT = objDir.uwParm_POS1; // Position 1 als OT
            mMC_SET_STATE(MC_STATE_SEEK);              // SEEK starten
            break;

        case MC_SIGNAL_SEEK_UD_POS2:

            objDir.uwParm_POS_OT = objDir.uwParm_POS2; // Position 2 als OT
            mMC_SET_STATE(MC_STATE_SEEK);              // SEEK starten
            break;

        case MC_SIGNAL_JOG_START:

            mMC_SET_STATE(MC_STATE_JOG); // JOG starten
            break;

        default:

            break;
        }

        // READY erzeugen: ------------------------------------------------
        //
        //  - HOME muß stattgefunden haben ( = implizit in diesem Zustand )
        //  - Parameter müssen gut sein
        //  - Stößel muß oberhalb POS6 sein
        //
        if (mHS2_GET_FLAG0_PARMOK && mHS2_GET_FLAG0_HOMEOK) // Wenn parameter gültig ?
        {
            if (!objDir.uwParm_POS_OT)
            {
                objDir.uwParm_POS_OT = objDir.uwParm_POS1;
            }
            if (objDir.uwParm_RAMPOS <= objDir.uwParm_POS6) // OT < POS6
            {
                mHS2_SET_DOUT_READY;
            }
            else
            {
                mHS2_CLR_DOUT_READY;
            }
        }

        // OT Drift-Überwachung -------------------------------------------
        //
        if (mHS2_GET_FLAG0_PARMOK) // Wenn parameter gültig ?
        {
            if (!mTIMER_GET_TMR3RUN           // Läuft beruhigungszeit ?
                && !mHS2_GET_HS2_FLAG_OTTIMER // Beruhigungszeit: 2000 ms
                && !mHS2_GET_HS2_FLAG_OTCORR  // Korrekturzyklus darf nicht schon laufen
            )
            {
                uwTimer3 = 2000;           // 2000 ms
                mTIMER_SET_TMR3RUN;        // Starten
                mHS2_SET_HS2_FLAG_OTTIMER; // Merken
            }

            if (!mTIMER_GET_TMR3RUN          // Beruhigungszeit schon fertig ?
                && mHS2_GET_HS2_FLAG_OTTIMER // Beruhigungszeit vorher gestartet ?
                && !mHS2_GET_HS2_FLAG_OTCORR // Korrekturzyklus darf nicht schon laufen
            )
            {
                mHS2_CLR_HS2_FLAG_OTTIMER; // Wurde gestartet und ist abgelaufen

                if (objDir.uwParm_POS_OT == objDir.uwParm_POS1) // OT = POS1
                {
                    // Stößel außerhalb des Fensters ?
                    if (objDir.uwParm_RAMPOS >
                            (objDir.uwParm_POS_OT +
                             ((uint16_t)objDir.ubParm_PARM_UT2 + (objDir.ubParm_PARM_UT2 >> 1))) ||
                        objDir.uwParm_RAMPOS <
                            (objDir.uwParm_POS_OT -
                             ((uint16_t)objDir.ubParm_PARM_OT2 + (objDir.ubParm_PARM_OT2 >> 1))))
                    {
                        // Ja: korrigieren !
                        mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
                        mHS2_SET_HS2_FLAG_OTCORR;     // Besonderer SEEK
                        McycleSeekStateMachine(MC_SIGNAL_SEEK_UD_POS1);
                    }
                }
                if (objDir.uwParm_POS_OT == objDir.uwParm_POS2) // OT = POS2
                {
                    // Stößel im Pos._Fenster ?
                    if (objDir.uwParm_RAMPOS >
                            objDir.uwParm_POS_OT + (uint16_t)objDir.ubParm_PARM_UT2 ||
                        objDir.uwParm_RAMPOS <
                            objDir.uwParm_POS_OT - (uint16_t)objDir.ubParm_PARM_OT2)
                    {
                        // Nein: korrigieren !
                        mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
                        mHS2_SET_HS2_FLAG_OTCORR;     // Besonderer SEEK
                        McycleSeekStateMachine(MC_SIGNAL_SEEK_UD_POS2);
                    }
                }
            }
        }
        else
        {
            mHS2_CLR_HS2_FLAG_OTCORR; // Keine Parameter -> Kein OT watch
            mHS2_SET_HS2_FLAG_OTTIMER;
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
//  Funktion    : void McycleWheelStateMachine( ubSignal);
//  Parameter   : -
//  Return      : -
//
// Diese State Machine läuft zur Bearbeitung eines WHEEL Zyklus.
//
// 09.10.03/Bra
//
//*********************************************************************
static void McycleWheelStateMachine(uint8_t ubSignal)
{
    switch (ubSignal) // State-globale Signale ?
    {
    default:

        break;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_WHEEL_START0: // WHEEL beginnen

        mHS2_CLR_HS2_FLAG_WHEELREQ; // Request Flag löschen

        if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PARMERR); // Status: keine guten Parameter
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);  // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                 // Fehler !
            return;
        }

        mHS2_SET_STATUS1(HS2_STATUS1_WHEEL_BUSY); // Status
        mHS2_SET_HS2_FLAG_ACK_BUSY;               // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_WHEEL);         // Status = Wheel
        mHS2_CLR_DOUT0_VALVES;                    // Alle Ventile aus
        mHS2_SET_DOUT_READY;                      // READY während WHEEL aktiv !!!
        mHS2_SET_DOUT_DOWN_HP;                    // Hochdruck zuschalten
        mHS2_SET_DOUT_S_DOWN;                     // Spule langsam nach unten
        uwTimer3 = 2000;                          // Timeout-Timer mit 2000ms vorbelegen
        mTIMER_SET_TMR3RUN;                       // Timeout-Timer starten
        uwTimer2 = 20;                            // Verzögerung für Vorerregung UP 20 ms
        mTIMER_SET_TMR2RUN;                       // Timer starten
        mMC_SET_STATE(MC_STATE_WHEEL_SEEKPOS5);   // nächster Zustand

        if (ubSignal == MC_SIGNAL_WHEEL_OFF) // START2 = 0, oder Data Signal
        {
            mHS2_CLR_DOUT_S_DOWN;                   // Spule Slow-Down aus
            mHS2_SET_DOUT_S_UP;                     // Spule Slow-Up   ein
            uwTimer3 = 2000;                        // Timeout 2000 ms für OT erreichen
            mTIMER_SET_TMR3RUN;                     // Timer starten
            mMC_SET_STATE(MC_STATE_WHEEL_SEEKPOS2); // Nächster Zustand: zurück zu OT
        }

        break;

    case MC_CYCLE_WHEEL_SEEKPOS5: // WHEEL: POS5 nach unten anfahren

        if (ubSignal == MC_SIGNAL_WHEEL_OFF) // START2 = 0, oder Data Signal
        {
            mHS2_CLR_DOUT_S_DOWN;                   // Spule Slow-Down aus
            mHS2_SET_DOUT_S_UP;                     // Spule Slow-Up   ein
            uwTimer3 = 2000;                        // Timeout 2000 ms für OT erreichen
            mTIMER_SET_TMR3RUN;                     // Timer starten
            mMC_SET_STATE(MC_STATE_WHEEL_STAYPOS5); // In POS5 warten
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout UT nicht erreicht
        {
            mHS2_SET_STATUS1(HS2_STATUS1_WHEEL_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_WHEEL_TIMEOUT);        // Nächster Zustand
            break;
        }

        if (objDir.uwParm_RAMPOS >
            objDir.uwParm_POS5 -
                (uint16_t)objDir.ubParm_PARM_UT2) // UT erreicht ? UT2 !!! P0047-01/Bra
        {
            mHS2_SET_DOUT_UT;     // Signal setzen
            mHS2_CLR_DOUT_S_DOWN; // Spule langsam down abschalten
            // mHS2_SET_BOOSTREQ_3;                    // Spule langsam up 4ms schnellerregen
            mMC_SET_STATE(MC_STATE_WHEEL_STAYPOS5); // In POS5 warten
        }

        if (ubSignal == MC_SIGNAL_WHEEL_OFF) // START2 = 0, oder Data Signal
        {
            mHS2_CLR_DOUT_DOWN_HP;                  // Hochdruck abschalten
            mHS2_CLR_DOUT_S_DOWN;                   // Spule Slow-Down aus
            mHS2_SET_DOUT_S_UP;                     // Spule Slow-Up   ein
            uwTimer3 = 2000;                        // Timeout 2000 ms für OT erreichen
            mTIMER_SET_TMR3RUN;                     // Timer starten
            mMC_SET_STATE(MC_STATE_WHEEL_SEEKPOS2); // Nächster Zustand: zurück zu OT
        }

        break;

    case MC_CYCLE_WHEEL_STAYPOS5: // WHEEL: warte in POS5 bis START2 = 0

        if (ubSignal == MC_SIGNAL_WHEEL_OFF) // START2 = 0, oder Data Signal
        {
            mHS2_CLR_DOUT_DOWN_HP;                  // Hochdruck abschalten
            mHS2_CLR_DOUT_S_DOWN;                   // Spule Slow-Down aus
            mHS2_SET_DOUT_S_UP;                     // Spule Slow-Up   ein
            uwTimer3 = 2000;                        // Timeout 2000 ms für OT erreichen
            mTIMER_SET_TMR3RUN;                     // Timer starten
            mMC_SET_STATE(MC_STATE_WHEEL_SEEKPOS2); // Nächster Zustand: zurück zu OT
        }
        break;

    case MC_CYCLE_WHEEL_SEEKPOS2: // WHEEL: nach oben seek POS2

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_WHEEL_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_WHEEL_TIMEOUT);        // Fehler
            break;
        }

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6) // Ready Fenster erreicht ?
        {
            mHS2_CLR_DOUT_UT; // Signal rücksetzen
                              // mHS2_SET_DOUT_READY;                 // READY geht nie low während
                              // WHEEL
            mHS2_CLR_HS2_FLAG_WHEELREQ;       // Request Flag löschen
            mHS2_SET_STATUS0(MC_CYCLE_WHEEL); // Status = Ready
        }

        if (objDir.uwParm_RAMPOS <
            objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT2) // OT erreicht ? OT2 !! P0047-01/Bra
        {
            mHS2_SET_BOOSTREQ_2;              // Ja, Spule langsam down 4ms schnellerregen
            mHS2_CLR_DOUT_S_UP;               // Spule langsam Up abschalten
            mHS2_CLR_DOUT_DOWN_HP;            // Hochdruck abschalten
            mMC_SET_STATE(MC_STATE_WHEEL_OT); // Fertig
        }

        if (ubSignal == MC_SIGNAL_WHEEL_ON) // Sofortiger Neustart?
        {
            mMC_SET_STATE(MC_STATE_WHEEL); // Gleich wieder starten
            break;
        }

        break;

    case MC_CYCLE_WHEEL_OT:

        if (ubSignal == MC_SIGNAL_WHEEL_ON) // Neustart?
        {
            mMC_SET_STATE(MC_STATE_WHEEL); // Ja, gleich wieder starten
            break;
        }
        else
        {
            mHS2_SET_STATUS1(HS2_STATUS1_WHEEL_OK); // Status
            mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Nein, Zyklus nicht mehr aktiv
            mTIMER_CLR_TMR3RUN;                     // TIMER wieder freigeben
            mMC_SET_STATE(MC_STATE_BASIC_READY);    // Zurück
        }
        break;

    case MC_CYCLE_WHEEL_TIMEOUT: // Timeout Behandlung

        // STATUS1 wurde bereits je nach Ursache gesetzt
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_WHEEL);     // Neuer Status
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

        mHS2_CLR_DOUT_UT;                         // Signal rücksetzen
        mHS2_CLR_HS2_FLAG_PUNCHREQ;               // Request Flag löschen
        mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_BUSY); // Status

        if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PARMERR); // Status: keine guten Parameter
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);  // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                 // Fehler !
            return;
        }

        mHS2_CLR_DOUT0_VALVES;
        mHS2_SET_HS2_FLAG_ACK_BUSY;                // Busy Flag setzen
        mHS2_SET_STATUS0(MC_CYCLE_PUNCH);          // Neuer Status
        mHS2_CLR_DOUT_READY;                       // Zyklus aktiv
        mHS2_CLR_DOUT_F_UP;                        // Spule Fast Up stromlos
        mHS2_SET_DOUT_DOWN_HP;                     // Hochdruck zuschalten
        mHS2_SET_DOUT_F_DOWN;                      // Spule Fast Down bestromen
        mHS2_SET_BOOSTREQ_0;                       // und Schnellerregen
        uwTimer2 = 10;                             // Zeitverzögerung für Vorerregung 10 ms
        mTIMER_SET_TMR2RUN;                        // Timer starten
        uwTimer3 = 1000;                           // Timeoutcounter vorbelegen 5000 ms
        mTIMER_SET_TMR3RUN;                        // Timer starten
        mMC_SET_STATE(MC_STATE_PUNCH_START1_WAIT); // Nächster Zustand
        break;

    case MC_CYCLE_PUNCH_START1_WAIT:

        if (!mTIMER_GET_TMR2RUN) // Wartezeit abgelaufen?
        {
            mMC_SET_STATE(MC_STATE_PUNCH_START1); // Ja => weiter
        }
        break;

    case MC_CYCLE_PUNCH_START1:

        if (objDir.uwParm_RAMPOS >
            objDir.uwParm_POS_OT + (uint16_t)objDir.ubParm_PARM_OT1) // OT verlassen ?
        {
            if (!mHS2_GET_FLAG0_HLTEST)
                mHS2_SET_DOUT_F_UP;             // Spule Fast Up vorerregen
            mMC_SET_STATE(MC_STATE_PUNCH_DOWN); // Ja => weiter
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_DOWN:

        if (objDir.uwParm_RAMPOS >
            (objDir.uwParm_POS5 - objDir.ubParm_UTREACHED)) // UT tatsächlich ?
            mHS2_SET_DOUT_UT;                               // Signal setzen

        if (objDir.uwParm_RAMPOS >
            objDir.uwParm_POS5 - (uint16_t)objDir.ubParm_PARM_UT1) // UT erreicht ?
        {
            mHS2_SET_DOUT_F_UP;   // P0047-03: Spule Fast Up ein (nochmal wegen HLTEST )
            mHS2_CLR_DOUT_F_DOWN; // Spule Fast Down stromlos
            // mHS2_CLR_DOUT_DOWN_HP;                  // Hochdruck erst ab READY abschalten
            mHS2_SET_BOOSTREQ_1;              // Spule Fast Up schnellerregen
            mMC_SET_STATE(MC_STATE_PUNCH_UT); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_UT:

        if (objDir.uwParm_RAMPOS >
            (objDir.uwParm_POS5 - objDir.ubParm_UTREACHED)) // UT tatsächlich ?
            mHS2_SET_DOUT_UT;                               // Signal setzen

        if (objDir.uwParm_RAMPOS <
            objDir.uwParm_POS5 - (uint16_t)objDir.ubParm_PARM_UT1) // UT verlassen ?
        {
            if (!mHS2_GET_FLAG0_HLTEST)
                mHS2_CLR_DOUT_F_UP; // Spule Fast Up stromlos

            mHS2_CLR_DOUT_DOWN_HP;            // 29.04.03 Daniel Haiber
            mMC_SET_STATE(MC_STATE_PUNCH_UP); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_UP:

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT1) // OT erreicht ?
        {
            mHS2_CLR_DOUT_DOWN_HP; // Hochdruck jetzt sicher abschalten
            if (mHS2_GET_FLAG0_HLTEST)
                mHS2_CLR_DOUT_F_UP; // Spule Fast Up stromlos
        }
        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6) // Ready Fenster erreicht ?
        {
            mHS2_CLR_DOUT_DOWN_HP;               // Hochdruck jetzt sicher abschalten
            mHS2_CLR_HS2_FLAG_PUNCHREQ;          // Request Flag löschen
            mHS2_SET_DOUT_READY;                 // Ready ausgeben
                                                 // mHS2_SET_DOUT_UT;						//
                                                 // P0047-07: UT Überwachung deaktiviert
            mMC_SET_STATE(MC_STATE_PUNCH_READY); // Nächster Zustand

            // Ready wird ausgegeben, nun muß auch UT da gewesen sein !!!
            //
            // P0047-07: Keine Fehlererzeugung mehr !
            // if ( ! mHS2_GET_DOUT_UT )				// Muß da gewesen sein !!!
            //{
            //	mHS2_SET_STATUS1 ( HS2_STATUS1_PUNCH_NOUT);	// UT nicht erreicht
            //    mMC_SET_STATE( MC_STATE_PUNCH_TIMEOUT);     // Ja => Fehlerzustand !
            //}
            mHS2_CLR_DOUT_UT; // Signal rücksetzen
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_READY:

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT1) // OT erreicht ?
        {
            if (mHS2_GET_FLAG0_HLTEST)
                mHS2_CLR_DOUT_F_UP;           // Spule Fast Up stromlos
            mMC_SET_STATE(MC_STATE_PUNCH_OT); // Fertig
        }
        if (ubSignal == MC_SIGNAL_PUNCH) // Sofortiger Neustart?
        {
            mMC_SET_STATE(MC_STATE_PUNCH); // Gleich wieder starten
            break;
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_OT:

        if (ubSignal == MC_SIGNAL_PUNCH) // Signal für Neustart?
        {
            mMC_SET_STATE(MC_STATE_PUNCH); // Gleich wieder starten
            break;
        }
        else
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_OK); // Status
            mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Nicht mehr Busy
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);       // Neuer Status

            mTIMER_CLR_TMR3RUN;        // P0047-04: TIMER wieder freigeben
            mHS2_CLR_HS2_FLAG_OTTIMER; // P0047-04: OT Korr. neue Wartezeit P0047-04

            mMC_SET_STATE(MC_STATE_BASIC_READY);
        }
        break;

    case MC_CYCLE_PUNCH_TIMEOUT:

        // STATUS1 wurde bereits gesetzt, je nach Ursache !
        mHS2_CLR_HS2_FLAG_ACK_BUSY;
        mHS2_SET_STATUS0(MC_CYCLE_PUNCH); // Neuer Status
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

        mHS2_CLR_HS2_FLAG_FORMREQ; // Request Flag löschen

        if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PARMERR); // Status: keine guten Parameter
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED);  // Befehl abweisen !
            mHS2_CLR_DOUT_NOERROR;                 // Fehler !
            return;
        }

        mHS2_SET_STATUS1(HS2_STATUS1_FORM_BUSY); // Status
        mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_FORM);         // Status = Prägen
        mHS2_CLR_DOUT0_VALVES;                   // Alle Ventuile aus
        mHS2_CLR_DOUT_READY;                     // Zyklus aktiv
        mHS2_SET_DOUT_DOWN_HP;                   // Hochdruck zuschalten
        mHS2_SET_DOUT_S_DOWN;                    // Spule langsam nach unten
        // mHS2_SET_BOOSTREQ_2;                 // Ohne Schnellerregung P0047-01/Bra
        uwTimer3 = 0x07D0;                        // Timeout-Timer mit 2000ms vorbelegen
        mTIMER_SET_TMR3RUN;                       // Timeout-Timer starten
        uwTimer2 = 0x11;                          // Verzögerung für Vorerregung UP 17ms
        mTIMER_SET_TMR2RUN;                       // Timer starten
        mMC_SET_STATE(MC_STATE_FORM_START1_WAIT); // nächster Zustand
        break;

    case MC_CYCLE_FORM_START1_WAIT:

        if (!mTIMER_GET_TMR2RUN) // Ist Verzögerungszeit abgelaufen?
        {
            mMC_SET_STATE(MC_STATE_FORM_START1); // Ja, nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_START1:

        if (objDir.uwParm_RAMPOS >
            objDir.uwParm_POS_OT + (uint16_t)objDir.ubParm_PARM_OT2) // OT verlassen ?
        {
            mMC_SET_STATE(MC_STATE_FORM_DOWN); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_DOWN:

        if (objDir.uwParm_RAMPOS >
            objDir.uwParm_POS5 -
                (uint16_t)objDir.ubParm_PARM_UT2) // UT erreicht ? UT2 !!! P0047-01/Bra
        {
            mHS2_SET_DOUT_UT;                         // Signal setzen
            mHS2_CLR_DOUT_S_DOWN;                     // Spule langsam down abschalten
            mHS2_SET_BOOSTREQ_3;                      // Spule langsam up 4ms schnellerregen
            uwTimer2 = (uint16_t)objDir.ubParm_TIME2; // Wartezeit im UT setzen
            mTIMER_SET_TMR2RUN;                       // Timer starten
            mMC_SET_STATE(MC_STATE_FORM_UT_WAIT);     // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout UT nicht erreicht
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_FORM_UT_WAIT:

        if (!mTIMER_GET_TMR2RUN) // Wartezeit abgelaufen?
        {
            mHS2_SET_DOUT_S_UP; // Ja, Spule Langsam Up ein
            // mHS2_SET_BOOSTREQ_3;                 // Ohne Schnellerregung P0047-01/Bra
            uwTimer3 = 0x07d0;            // Timeout-Timer aufziehen
            mTIMER_SET_TMR3RUN;           // Timer starten
            ubMcState = MC_CYCLE_FORM_UT; // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_UT:

        if (objDir.uwParm_RAMPOS <
            objDir.uwParm_POS5 - (uint16_t)objDir.ubParm_PARM_UT2) // UT verlassen ?
        {
            mMC_SET_STATE(MC_STATE_FORM_UP); // Ja nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Fehler
            break;
        }
        break;

    case MC_CYCLE_FORM_UP:

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6) // Ready Fenster erreicht ?
        {
            mHS2_CLR_DOUT_UT;                   // Signal rücksetzen
            mHS2_SET_DOUT_READY;                // Ready ausgeben
            mHS2_CLR_HS2_FLAG_FORMREQ;          // Request Flag löschen
            mHS2_SET_STATUS0(MC_CYCLE_FORM);    // Status = Ready
            mMC_SET_STATE(MC_STATE_FORM_READY); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_READY:

        if (objDir.uwParm_RAMPOS <
            objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT2) // OT erreicht ? OT2 !! P0047-01/Bra
        {
            mHS2_SET_BOOSTREQ_2;             // Ja, Spule langsam down 4ms schnellerregen
            mHS2_CLR_DOUT_S_UP;              // Spule langsam Up abschalten
            mHS2_CLR_DOUT_DOWN_HP;           // Hochdruck abschalten
            mMC_SET_STATE(MC_STATE_FORM_OT); // Fertig
        }
        if (ubSignal == MC_SIGNAL_FORM) // Sofortiger Neustart?
        {
            mHS2_SET_BOOSTREQ_2;          // Ja, Spule langsam down 4ms Schnellerregen
            mHS2_CLR_DOUT_S_UP;           // Spule langsam Up ausschalten
            mMC_SET_STATE(MC_STATE_FORM); // Gleich wieder starten
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Fehler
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
        mHS2_SET_STATUS0(MC_CYCLE_FORM);      // Neuer Status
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
static void McycleHomeStateMachine(uint8_t ubSignal)
{
    switch (ubMcState)
    {
    case MC_CYCLE_HOME_START:

        mHS2_SET_STATUS1(HS2_STATUS1_HOME_BUSY); // Status
        mHS2_CLR_FLAG0_HOMEOK;                   // Neuer Versuch
        mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_HOME);         // Neuer Status
        mHS2_CLR_DOUT_READY;                     // Kein Ready
        mHS2_CLR_DOUT0_VALVES;                   // Alle Ventuile aus
        mMC_SET_STATE(MC_STATE_HOME_F_UP);       // Nächster Zustand
        objDir.uwParm_POS_OT = 0;
        break;

    case MC_CYCLE_HOME_F_UP:

        mHS2_SET_DOUT_DOWN_HP;                  // Hochdruck wieder ein - AUS P0047-02/Bra
        mHS2_SET_DOUT_F_UP;                     // Spule Fast Up bestromen
        uwTimer2 = 50;                          // Timer vorbelegen 50 ms P0047-01/Bra
        mTIMER_SET_TMR2RUN;                     // Timer starten
        mMC_SET_STATE(MC_STATE_HOME_F_UP_WAIT); // Nächster Zustand
        break;

    case MC_CYCLE_HOME_F_UP_WAIT:

        if (!mTIMER_GET_TMR2RUN) // Ist Zeit abgelaufen?
        {
            mHS2_CLR_DOUT_F_UP; // Spule Fast Up stromlos
            mHS2_SET_DOUT_S_UP; // Spule Slow Up bestromen
            uwTimer3 = 5000;    // TIMEOUT COUNTER vorbelegen 5000 ms dezimal P0047-02/Bra
            mTIMER_SET_TMR3RUN; // TIMEOUT COUNTER starten
            mMC_SET_STATE(MC_STATE_HOME_SEEK_1); // Nächster Zustand
        }
        break;

    case MC_CYCLE_HOME_SEEK_1:

        if (objDir.uwParm_RAMPOS < HS2_REFPOS1) // Stössel oberhalb Parameter 1?
        {
            mHS2_CLR_DOUT_S_UP;   // Spule Slow Up stromlos
            mHS2_SET_DOUT_S_DOWN; // Spule Slow Down bestromen
            uwTimer3 = 500;       // TIMEOUT COUNTER vorbelegen 500 ms dezimal P0047-01/Bra
            mTIMER_SET_TMR3RUN;   // TIMEOUT COUNTER starten
            mMC_SET_STATE(MC_STATE_HOME_SEEK_2); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);        // Ja !
        }
        break;

    case MC_CYCLE_HOME_SEEK_2:

        if (objDir.uwParm_RAMPOS > HS2_REFPOS2) // Stössel unterhalb Parameter 2?
        {
            mHS2_CLR_DOUT_S_DOWN;               // Spule Slow Down stromlos
            mMC_SET_STATE(MC_STATE_HOME_READY); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);        // Ja !
        }
        break;

    case MC_CYCLE_HOME_READY:

        mHS2_SET_STATUS1(HS2_STATUS1_HOME_OK);  // Status
        mHS2_CLR_DOUT_S_DOWN;                   // Spule Slow Down stromlos
        mHS2_CLR_DOUT_S_UP;                     // Spule Slow Up stromlos
        mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Zyklus nicht mehr aktiv
        mHS2_CLR_DOUT_DOWN_HP;                  // Hochdruck abschalten
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED); // Zurück
        mHS2_SET_DOUT_NOERROR;                  // Fehlerbit löschen !
        mHS2_SET_FLAG0_HOMEOK;                  // Erfolg merken
        break;

    case MC_CYCLE_HOME_TIMEOUT:

        // STATUS0 wurde bereits je nach Ursache gesetzt !
        mHS2_CLR_DOUT_DOWN_HP;                // Hochdruck abschalten
        mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        break;
    }
    return;
}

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
static void McycleSeekStateMachine(uint8_t ubSignal)
{
    // uint8_t ubOffset = 0;                      // Offset ist Richtungsabhängig !

    if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
    {
        mMC_SET_STATE(MC_CYCLE_BASIC_LOCKED); // Befehl abweisen !
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        mHS2_CLR_DOUT_READY;                  // Fehler !
        return;
    }

    switch (ubSignal)
    {
    case MC_SIGNAL_SEEK_UD_POS1: // Position 1 ?

        objDir.uwParm_POS_OT = objDir.uwParm_POS1;
        mHS2_CLR_HS2_FLAG_SEEKPOS1REQ;
        mMC_SET_STATE(MC_STATE_SEEK);
        break;

    case MC_SIGNAL_SEEK_UD_POS2: // Position 2 ?

        objDir.uwParm_POS_OT = objDir.uwParm_POS2;
        mHS2_CLR_HS2_FLAG_SEEKPOS2REQ;
        mMC_SET_STATE(MC_STATE_SEEK);
        break;

    default:

        break;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_SEEK_START:

        mHS2_CLR_DOUT0_VALVES;                   // Alle Ventile aus
        mHS2_SET_STATUS1(HS2_STATUS1_SEEK_BUSY); // Status
        mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_SEEK);         // Status seek
        // ubOffset =  objDir.ubParm_PARM_OT2;     		// Fenster: muß Richtungsabhängig
        // sein ! P0047-01/Bra
        uwTimer3 = 5000;    // TIMEOUT COUNTER vorbelegen 5000ms P0047-01/Bra Dezimal !
        mTIMER_SET_TMR3RUN; // TIMEOUT COUNTER starten

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT) // Stössel oberhalb?
        {
            // Wieder mit Hochdruck (P0047-02/Bra), "ubOffset" wird implizit bestimmt P0047-01/Bra
            mHS2_SET_DOUT_DOWN_HP;             // Hochdruck zuschalten
            mHS2_SET_DOUT_S_DOWN;              // Spule Slow Down bestromen
            mHS2_CLR_DOUT_S_UP;                // Andere Spule AUS P0047-01/Bra
            mMC_SET_STATE(MC_STATE_SEEK_DOWN); // Nächster Zustand: auf Position warten
            break;
        }
        else if (objDir.uwParm_RAMPOS > objDir.uwParm_POS_OT) // Stössel unterhalb?
        {
            // Wieder mit Hochdruck (P0047-02/Bra), "ubOffset" wird implizit bestimmt P0047-01/Bra
            mHS2_SET_DOUT_DOWN_HP;           // Hochdruck zuschalten
            mHS2_SET_DOUT_S_UP;              // Spule Slow Up bestromen
            mHS2_CLR_DOUT_S_DOWN;            // Andere Spule AUS P0047-01/Bra
            mMC_SET_STATE(MC_STATE_SEEK_UP); // Nächster Zustand: auf Position warten
            break;
        }
        else
        {
            mMC_SET_STATE(MC_STATE_SEEK_END); // Stössel im Fenster => Ende
            break;
        }

        break;

    case MC_CYCLE_SEEK_DOWN:

        if (objDir.uwParm_RAMPOS >
            (objDir.uwParm_POS_OT - (uint16_t)objDir.ubParm_PARM_UT2)) // Stössel unterhalb oberer
        {                                                              // Grenze?
            mHS2_CLR_DOUT_S_DOWN;                                      // Spule Slow Down Stromlos
            mHS2_SET_BOOSTREQ_3;                                       // Boost Puls auf Slow-UP
            mMC_SET_STATE(MC_STATE_SEEK_END);                          // Fertig ! P0047-01/Bra
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_SEEK_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);        // Timeout Behandlung
        }
        break;

    case MC_CYCLE_SEEK_UP:

        if (objDir.uwParm_RAMPOS <
            (objDir.uwParm_POS_OT + (uint16_t)objDir.ubParm_PARM_OT2)) // Stössel oberhalb unterer
        {                                                              // Grenze?
            mHS2_CLR_DOUT_S_UP;                                        // Spule Slow Up Stromlos
            mHS2_SET_BOOSTREQ_2;                                       // Boost Puls auf Slow-DOWN
            mMC_SET_STATE(MC_STATE_SEEK_END);                          // Fertig ! P0047-01/Bra
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_SEEK_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);        // Timeout Behandlung
        }

        break;

    case MC_CYCLE_SEEK_END:

        mHS2_SET_STATUS1(HS2_STATUS1_SEEK_OK); // Status
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);      // Status Ready
        mHS2_CLR_DOUT_DOWN_HP;                 // Hochdruck abschalten
        mHS2_CLR_DOUT_S_UP;                    // Spule Slow Up Stromlos
        mHS2_CLR_DOUT_S_DOWN;                  // Spule Slow Down Stromlos
        mHS2_SET_DOUT_READY;                   // Ready ausgeben
        mHS2_CLR_HS2_FLAG_ACK_BUSY;            // Zyklus nicht mehr aktiv
        mTIMER_CLR_TMR3RUN;                    // TIMER wieder freigeben
        mMC_SET_STATE(MC_STATE_BASIC_READY);   // Zurück
        mHS2_SET_HS2_FLAG_SEEKFINISH;          // Beendigung signalisieren
        if (mHS2_GET_HS2_FLAG_OTCORR)          // Ist es ein OT-Drift Kompensationszyklus ?
            mHS2_CLR_HS2_FLAG_OTCORR;          // Ja: fertig melden

        break;

    case MC_CYCLE_SEEK_TIMEOUT:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        break;
    }

    return;
}
//*********************************************************************
//
//  Funktion    : void McycleJogStateMachine( ubSignal );
//  Parameter   : Externe Signale
//  Return      : -
//
// Diese State Machine läuft zum Joggen.
//
//*********************************************************************
static void McycleJogStateMachine(uint8_t ubSignal)
{
    switch (ubSignal) // Globale Signale
    {
    case MC_SIGNAL_JOG_STOP: // JOG Ende

        mMC_SET_STATE(MC_STATE_BASIC_READY);
        break;

    default:

        break;
    }

    if (ubMcCycle != MC_CYCLE_JOG) // Durch globales Signal geändert ?
        return;

    switch (ubMcState)
    {
    case MC_CYCLE_JOG_START:

        objDir.uwParm_POS_OT = 0;         // Bei Rückkehr zu NORMAL kein OT-Seek !
        mHS2_SET_STATUS0(MC_CYCLE_JOG);   // Status: JOG
        mHS2_CLR_DOUT0_VALVES;            // Alle Ventuile aus
        mHS2_CLR_DOUT_READY;              // Zyklus aktiv
        mMC_SET_STATE(MC_STATE_JOG_WAIT); // Nächster Zustand: warten auf Signal
        break;

    case MC_CYCLE_JOG_WAIT:

        if (mHS2_GET_DIN_START1 && !mHS2_GET_DIN_START2)
        {
            mHS2_CLR_DOUT_S_UP;    // Spule Slow Up aus
            mHS2_SET_DOUT_S_DOWN;  // Spule Slow Down bestromen
            mHS2_SET_DOUT_DOWN_HP; // Hochdruck zuschalten
        }
        else if (!mHS2_GET_DIN_START1 && mHS2_GET_DIN_START2)
        {
            mHS2_CLR_DOUT_S_DOWN;  // Spule Slow Down aus
            mHS2_SET_DOUT_S_UP;    // Spule Slow Up bestromen
            mHS2_SET_DOUT_DOWN_HP; // Hochdruck zuschalten
        }
        else
        {
            mHS2_CLR_DOUT_S_DOWN;  // Spule Slow Down aus
            mHS2_CLR_DOUT_S_UP;    // Spule Slow Up aus
            mHS2_CLR_DOUT_DOWN_HP; // Hochdruck aus
        }
        break;

    default:

        mHS2_CLR_HS2_FLAG_ACK_BUSY;           // Zyklus nicht mehr aktiv
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Status gesperrt
        mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
        mHS2_CLR_DOUT_NOERROR;                // Fehler !
        break;
    }
    return;
}

//----------------------------------------------------------------------
//
//  Funktion    : uint8_t Asy232Init( uint8_t ubBaudrate )
//  Parameter   : ubBaudrate 0 -  1200 Baud
//                           1 -  9600 Baud
//                           2 - 19200 Baud
//                           3 - 38400 Baud
//  Return      :  0 - Ok
//                 1 - Error
//
// Der UART des PIC wird initialisiert.
//
//----------------------------------------------------------------------
static uint8_t Asy232init(uint8_t ubBaudrate)
{
    // uint8_t ubRet = 0;

    // trisc6 = 0;   // PORT C6 = TXD
    // trisc7 = 1;   // PORT C7 = RXD
    // TXSTA = 0x22; // 8 Bit, TXen, Async, Low Baud, TXempty
    // RCSTA = 0x90; // Receive 8 Bit

    // switch (ubBaudrate)
    // {
    // case ASY_BAUD_1200_8_20MHZ:
    //     SPBRG = 0xFF;
    //     break;
    // case ASY_BAUD_9600_8_20MHZ:
    //     SPBRG = 0x20;
    //     break;
    // case ASY_BAUD_19200_8_20MHZ:
    //     SPBRG = 0x0F;
    //     break;
    // case ASY_BAUD_38400_8_20MHZ:
    //     SPBRG = 0x07;
    //     break;
    // default:
    //     ubRet = 1; // Parameter-Fehler !!!
    //     break;
    // }

    // RCREG = 0; /*Empfangsregister löschen*/

    // if (ubRet == 0)
    // {
    //     mASY232_AKTIVATE_RX;
    // }
    // return (ubRet);

    return 0;
}

//*********************************************************************
//
//  Funktion    : uint8_t Asy232comHandler( void )
//  Parameter   : -
//  Return      : -
//                 1 - Error
//
// Wird zeitgesteuert im Interrupt mit 5 kHz aufgerufen.
//
// Empfangs- bzw. Sende-Puffer bearbeiten.
//
//*********************************************************************
static uint8_t Asy232comHandler()
{
    if (Rs232_RxGotOverrun()) // Overrun?
    {
        uint8_t received = Rs232_RxReadDataRegister(); // reset ORE bit by reading RDR
        UNUSED(received);
        // cren = 0;                 // RX anhalten ..
        // cren = 1;                 // und freigeben - löscht den OERR !
        mASY232_CLR_INDEX_COM;    // RX-Buf reset
        mASY232_SET_ERR_COM_FLAG; // Fehler signalisieren
        Error_Handler();
    }

    if (Rs232_RxHasByteToRead() && mASY232_GET_RX_FLAG) // RX-Mode und Zeichen im UART
    {
        ubComBuffer[mASY232_GET_INDEX_COM] = Rs232_RxReadDataRegister(); // Zeichen ablegen

        ubTimer0 = 250; // Timeout für nächstes Zeichen
        mTIMER_SET_TMR0RUN;
        mASY232_SET_INDEX_COM((mASY232_GET_INDEX_COM + 1)); // Buffer-Pointer weiterschalten

        if (mASY232_GET_INDEX_COM == ASY232_PROT_LENGTH) // Telegramm vollständig ?
        {
            mASY232_CLR_RX_FLAG; // Fertig melden
        }
    }

    if (mASY232_GET_INDEX_COM < 4 // Timeout bei RX ?
        && mASY232_GET_INDEX_COM && !mTIMER_GET_TMR0RUN && mASY232_GET_RX_FLAG)
    {
        mASY232_CLR_INDEX_COM;    // RX-Buffer verwerfen
        mASY232_SET_ERR_COM_FLAG; // Fehler melden
    }

    if (mASY232_GET_TX_FLAG) // Telegramm Senden ?
    {
        // if (!txen) // Vor erstem byte aktivieren
        // {
        //     mASY232_AKTIVATE_TX;
        // }
        if (Rs232_CanWriteNextByteForTx() && (mASY232_GET_INDEX_COM)) // UART frei ?
        {
            Rs232_TxWriteDataRegister(
                ubComBuffer[ASY232_PROT_LENGTH -
                            mASY232_GET_INDEX_COM]); // Zeichen aus TX-Buffer auf UART schreiben
            mASY232_SET_INDEX_COM((mASY232_GET_INDEX_COM - 1)); // TX-Buf Ptr weiterschalten
        }
        if (Rs232_TxIsCompleted() && !mASY232_GET_INDEX_COM) // Telegramm vollst. 'raus ?
        {
            mASY232_CLR_TX_FLAG; // Fertig melden
            // mASY232_AKTIVATE_RX; // Auf Empfang schalten
            mASY232_SET_RX_FLAG;
        }
    }

    return 0;
}

//--------------------- Ende: ASY232.C -------------------------------------

static uint8_t ubSignal;

void Init_P0047_10()
{
    Hs2DInInit();
    Hs2DOutInit();
    SwitchXBit_init();
    //    UartInit();
    Rs232_Init();
    //    Adc_init();
    adc_init();

    ubSignal = 0;

    // WarmStart:
    // HwInitPic16f874();                 // Initialisierung Pic
    // TODO: Hardware init

    HS2InitVariables();                // Vorbelegen
    Hs2MessageHandler(1);              // P0047-03: State Machine initialisieren
    Asy232init(ASY_BAUD_9600_8_20MHZ); // Schnittstelleninitialisierung
    Hs2ReadDINs();                     // Dip-Switch lesen
    if (objDir.ubParm_MODE == 0x0F)    // Selbsttest ?
    {
        // TODO: Selftest
        //  Selftest();                    // Aufruf Selbsttest Funktion
    }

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

void Loop_P0047_10()
{
    if (!mHS2_GET_DIN_RUN) // RUN von PLC ?
    {
        // TODO: Reset
        // goto WarmStart;
    }

    ubDIN0_OLD = objDir.ubParm_DIN0; // Vorgeschichte für Flankenerkennung
    Hs2ReadDINs();                   // Digitale Eingänge lesen
    Hs2ReadAIN0();                   // Analogwert lesen

    ubSignal = Hs2GetSignal();       // HW Signal (braucht Flankenerkennung)
    McycleStateMachine(ubSignal);    // Nachricht verarbeiten
    Hs2WriteDOUTs();                 // Digitale Ausgänge schreiben
    ubSignal = Hs2MessageHandler(0); // Telegramm verarbeiten
    if (ubSignal == MC_SIGNAL_RESET) // Resetbehandlung
    {
        // TODO: Reset
        // goto WarmStart;
    }

    McycleStateMachine(ubSignal); // Nachricht verarbeiten
    Hs2WriteDOUTs();              // Digitale Ausgänge schreiben

    Hs2GenerateBoosterSignal(); // Bearbeitung Boostausgänge
}

void Task_P0047_10()
{
    timer0_isr();
}
