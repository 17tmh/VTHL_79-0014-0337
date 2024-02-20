#include "P0047_89.h"
#include <stdbool.h>
#include <stdint.h>
#include "stm32g0xx_hal.h"
#include "Rs232.h"
#include "Hs2DigitalIn.h"
#include "Hs2DigitalOut.h"
#include "SwitchXBit.h"
// #include "Adc.h"
#include "main.h"

#define HS2_FW_VERSION_MAJOR 47
#define HS2_FW_VERSION_MINOR 89

/*********************************************************************
 *
 * Modul	: HS2.H
 * Autor	: Bert Brahmer, H+L hydraulic, D71277 Rutesheim
 * Inhalt	: Hauptmodul für HS2
 *
 * Datum    : 26.02.02/Bra (in Arbeit)
 *            Programmgerüst.
 *
 *            04.09.02/Hai
 *            Angepasst für HKE mit Niederhalter
 *
 *********************************************************************
 */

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
                               // HS2Flags.6 = Niederhalter

static uint8_t ubDilSwitch = 0;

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
#define mHS2_GET_HS2_FULL      1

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
#define mHS2_GET_HS2_FLAG_NH         (ubHS2Flags & 0x40)
#define mHS2_SET_HS2_FLAG_NH         (ubHS2Flags |= 0x40)
#define mHS2_CLR_HS2_FLAG_NH         (ubHS2Flags &= ~0x40)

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
#define HS2_MODE_14 0x0E
#define HS2_MODE_15 0x0F

#define HS2_REFPOS1 180
#define HS2_REFPOS2 200

#define mHS2_GET_MODE1 (objDir.ubParm_MODE == 0x01)
#define mHS2_GET_MODE2 (objDir.ubParm_MODE == 0x02)
#define mHS2_GET_MODE3 (objDir.ubParm_MODE == 0x03)
#define mHS2_GET_MODE4 (objDir.ubParm_MODE == 0x04)
#define mHS2_GET_MODE5 (objDir.ubParm_MODE == 0x05)

#define mHS2_GET_DOUT_L1_DOWN (objDir.ubParm_DOUT0 & 0x01)
#define mHS2_SET_DOUT_L1_DOWN (objDir.ubParm_DOUT0 |= 0x01)
#define mHS2_CLR_DOUT_L1_DOWN (objDir.ubParm_DOUT0 &= ~0x01)
#define mHS2_GET_DOUT_L2_UP   (objDir.ubParm_DOUT0 & 0x02)
#define mHS2_SET_DOUT_L2_UP   (objDir.ubParm_DOUT0 |= 0x02)
#define mHS2_CLR_DOUT_L2_UP   (objDir.ubParm_DOUT0 &= ~0x02)
#define mHS2_GET_DOUT_L1_NH   (objDir.ubParm_DOUT0 & 0x04)
#define mHS2_SET_DOUT_L1_NH   (objDir.ubParm_DOUT0 |= 0x04)
#define mHS2_CLR_DOUT_L1_NH   (objDir.ubParm_DOUT0 &= ~0x04)
#define mHS2_GET_DOUT_L2_NH   (objDir.ubParm_DOUT0 & 0x08)
#define mHS2_SET_DOUT_L2_NH   (objDir.ubParm_DOUT0 |= 0x08)
#define mHS2_CLR_DOUT_L2_NH   (objDir.ubParm_DOUT0 &= ~0x08)
#define mHS2_GET_DOUT_SCODE_0 (objDir.ubParm_DOUT0 & 0x10)
#define mHS2_SET_DOUT_SCODE_0 (objDir.ubParm_DOUT0 |= 0x10)
#define mHS2_CLR_DOUT_SCODE_0 (objDir.ubParm_DOUT0 &= ~0x10)
#define mHS2_GET_DOUT_SCODE_1 (objDir.ubParm_DOUT0 & 0x20)
#define mHS2_SET_DOUT_SCODE_1 (objDir.ubParm_DOUT0 |= 0x20)
#define mHS2_CLR_DOUT_SCODE_1 (objDir.ubParm_DOUT0 &= ~0x20)
#define mHS2_GET_DOUT_READY   (objDir.ubParm_DOUT0 & 0x40)
#define mHS2_SET_DOUT_READY   (objDir.ubParm_DOUT0 |= 0x40)
#define mHS2_CLR_DOUT_READY   (objDir.ubParm_DOUT0 &= ~0x40)
#define mHS2_GET_DOUT_NOERROR (objDir.ubParm_DOUT0 & 0x80)
#define mHS2_SET_DOUT_NOERROR (objDir.ubParm_DOUT0 |= 0x80)
#define mHS2_CLR_DOUT_NOERROR (objDir.ubParm_DOUT0 &= ~0x80)
#define mHS2_CLR_DOUT0_ALL    (objDir.ubParm_DOUT0 = 0x00)
#define mHS2_CLR_DOUT0_VALVES                                                                      \
    mHS2_CLR_DOUT_L1_DOWN;                                                                         \
    mHS2_CLR_DOUT_L2_UP;                                                                           \
    mHS2_CLR_DOUT_L1_NH;                                                                           \
    mHS2_CLR_DOUT_L2_NH

#define mHS2_SET_ENABLE_BOOSTER (ENBOOST = 0)
#define mHS2_CLR_ENABLE_BOOSTER (ENBOOST = 1)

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

#define mHS2_GET_DIN_RUN (objDir.ubParm_DIN0 & 0x01)
// #define mHS2_GET_DIN_UDSEL   	(objDir.ubParm_DIN0   &  0x02)
#define mHS2_GET_DIN_START1 (objDir.ubParm_DIN0 & 0x04)
#define mHS2_GET_DIN_START2 (objDir.ubParm_DIN0 & 0x08)
#define mHS2_GET_DIN_UT     (objDir.ubParm_DIN0 & 0x10)
#define mHS2_GET_DIN_OT     (objDir.ubParm_DIN0 & 0x20)
#define mHS2_GET_DIN_NH     (objDir.ubParm_DIN0 & 0x02)

#define mHS2_GET_DIN_RUN_OLD (ubDIN0_OLD & 0x01) // P0047-82/Hai
// #define mHS2_GET_DIN_UDSEL_OLD  (ubDIN0_OLD & 0x02)			// P0047-01/Bra
#define mHS2_GET_DIN_START1_OLD (ubDIN0_OLD & 0x04) // P0047-01/Bra
#define mHS2_GET_DIN_START2_OLD (ubDIN0_OLD & 0x08) // P0047-01/Bra
#define mHS2_GET_DIN_NH_OLD     (ubDIN0_OLD & 0x02) // P0047-85/Hai

#define mHS2_SET_STATUS0(x) (objDir.ubParm_STATUS0 = x)
#define mHS2_GET_STATUS0    (objDir.ubParm_STATUS0)
#define mHS2_SET_STATUS1(x) (objDir.ubParm_STATUS1 = x)
#define mHS2_GET_STATUS1    (objDir.ubParm_STATUS1)

// Port defines

// static bool DIN0;
// static bool DIN1;
// static bool DIN2;
// static bool DIN3;
// static bool DIN4;
// static bool DIN5;
//
// static bool DOUT0;
// static bool DOUT1;
// static bool DOUT2;
// static bool DOUT3;
// static bool DOUT4;
// static bool DOUT5;
// static bool DOUT6;
// static bool DOUT7;

static bool ENBOOST;

static bool BOOST0;
static bool BOOST1;
static bool BOOST2;
static bool BOOST3;

// static bool SWITCH_BIT1;
// static bool SWITCH_BIT2;
// static bool SWITCH_BIT3;
// static bool SWITCH_BIT4;

// void main( void);
static void    HS2InitVariables(void);
static uint8_t Hs2MessageHandler(uint8_t);
static uint8_t Hs2WriteData(void);
static uint8_t Hs2ReadData(void);
static void    Hs2GenerateBoosterSignal(void);
static void    Hs2ReadDINs(void);
static void    Hs2WriteDOUTs(void);
static void    Hs2ReadAIN0(void);
static uint8_t Hs2GetSignal(void);
static uint8_t HS2ParameterCheck(void);
static void    HS2ParmSet1(void);
static void    HS2ParmSet2(void);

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

static uint8_t  ubTimer0 = 0;
static uint8_t  ubTimer1;
static uint16_t uwTimer2;
static uint16_t uwTimer3;
static uint16_t ubTimer1msPrescale;
static uint8_t  ubTimerFlag; // ubTimerFlag.0 = TMR0RUN
                             // ubTimerFlag.1 = TMR1RUN
                             // ubTimerFlag.2 = TMR2RUN
                             // ubTimerFlag.3 = TMR3RUN
                             // ubTimerFlag.4..7 = frei

//---------------------------- Ende: TIMER.C -----------------------------------------

//------------------------------------------------------------------
//
// Modul	: Asy232.H
// Autor	: Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt	: Defines und Deklarationen für Modul Asy232.C
//
// Datum    : 27.06.02/Hai (in Arbeit)
//
// Datum    : 31.07.02/Bra P0047-02
//
//------------------------------------------------------------------

//------------ Konstanten ------------------------------------------------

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

//------------ Variablen -------------------------------------------------

static uint8_t ubComBuffer[4]; // Gleichzeitig RX- und TX-Buffer
static uint8_t ubComCtrl;      // Bit[3..0] = Buffer Pointer
                               // Bit 4     = RX mode
                               // Bit 5     = TX mode
                               // Bit 6     = ERROR Flag

//------------ Prototypen ------------------------------------------------

static uint8_t Asy232init(uint8_t ubBaudrate);
// static uint8_t Asy232getRXstatus(void);
// static uint8_t Asy232rxByte(uint8_t *ubRXbyte);
// static uint8_t Asy232rx4Byte(uint8_t *ubBuffer);
// static uint8_t Asy232txBytes(uint8_t *ubRXstring, uint8_t ublength);
static uint8_t Asy232comHandler(void);

//------------------- Ende: ASY232.H -------------------------------------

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

static uint8_t ubMcCycle; // MSB
static uint8_t ubMcState; // LSB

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

#define mMC_SET_STATE(x)                                                                           \
    ubMcCycle = (x >> 8);                                                                          \
    ubMcState = (x & 0x0FF);

#define MC_CYCLE_BASIC 0x00 // Grundzustand: kein Arbeitshub aktiv
#define MC_CYCLE_HOME  0x01 // Referenzfahrt
#define MC_CYCLE_SEEK  0x02 // POS1 / POS2 anfahren
#define MC_CYCLE_PUNCH 0x03 // Stanzhub
#define MC_CYCLE_FORM  0x04 // Umformhub
#define MC_CYCLE_JOG   0x05 // Jogbetrieb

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

static void McycleStateMachine(uint8_t ubSignal); // Nur diese Funktion wird von main aufgerufen
static void McycleBasicStateMachine(uint8_t ubSignal); // Grundzustand
static void McyclePunchStateMachine(uint8_t ubSignal); // Stanzhub
static void McycleFormStateMachine(uint8_t ubSignal);  // Umformhub
// static void McycleHomeStateMachine(uint8_t ubSignal);  // Home
// static void McycleSeekStateMachine(uint8_t ubSignal);  // Position anfahren
// static void McycleJogStateMachine(uint8_t ubSignal);   // Joggen

/******************* Ende: MCYCLE.H *********************************************************/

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

// #fuses HS,NOWDT,NOPROTECT                   // Fuses o.k. ? Für Seriencode: PROTECT !
// #use delay(clock=20000000)

//

// #ifdef  CCS_PIC_C
// #define HLTYPE_LITTLE_ENDIAN 1              // Variablen: Low-High Byte Folge
// #endif

//

//
//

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

    ubComCtrl = 0; // ASY232 Flags Init

    ubDIN0_OLD = 0;                   // HS2 Variablen Init
    ubPtr      = &objDir.ubParm_CMD0; // 32 Bytes HOST parameter löschen
    ubCnt      = 32;
    while (ubCnt--)
        *ubPtr++ = 0;

    mHS2_CLR_ENABLE_BOOSTER;          // Default: aus
    objDir.ubParm_PARM_BOOST = 4 * 5; // Default: 4 ms * 5 kHz

    ubDIN0_OLD          = 0;
    objDir.ubParm_DOUT0 = 0;
    ubHS2Flags          = 0;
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
    mHS2_CLR_ENABLE_BOOSTER;          // Hier ausgeschaltet wegen Simulator Eingängen!!!
    objDir.ubParm_PARM_BOOST = 4 * 5; // 4 ms * 5 kHz
    switch (objDir.ubParm_MODE)
    {
    case HS2_MODE_0: // Nichts

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_CLR_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        break;

    case HS2_MODE_1: // Nichts

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_CLR_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        break;

    case HS2_MODE_2: // HKE mit Niederhalter

        HS2ParmSet2();           // Parametersatz Nr. 2
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_3: // HKE mit Niederhalter ohne RS232 NH - L2 wird bestromt, wenn X1 - 8 High

        HS2ParmSet2();           // Parametersatz Nr. 2
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_4: // HKE mit Niederhalter ohne RS232 NH - L1 - L2 stromlos wenn High - Low Flanke
                     // X1 - 8

        HS2ParmSet2();           // Parametersatz Nr. 2
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_5: // Wie Mode 3 jedoch ohne Hd Abschaltung NH mit verl. UT

        HS2ParmSet2();           // Parametersatz Nr. 2
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_14: // HKL NG10, 20to Zylinder, 100 mm Poti

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_CLR_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        break;

    default:

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_CLR_ENABLE_BOOSTER; // Hier AUSgeschaltet wegen Simulator Eingängen!!!
        break;
    }

    ubDIN0_OLD          = 0;
    objDir.ubParm_DOUT0 = 0;
    ubHS2Flags          = 0;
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
    objDir.ubParm_PARM_OT1  = 0;
    objDir.ubParm_PARM_UT1  = 0;
    objDir.ubParm_PARM_OT2  = 0;
    objDir.ubParm_PARM_UT2  = 0;
    objDir.ubParm_UTREACHED = 0;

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
static void HS2ParmSet2(void)
{
    objDir.uwParm_POS1      = 1;
    objDir.uwParm_POS2      = 1;
    objDir.uwParm_POS5      = 1;
    objDir.uwParm_POS6      = 1;
    objDir.ubParm_PARM_OT1  = 1;
    objDir.ubParm_PARM_UT1  = 1;
    objDir.ubParm_PARM_OT2  = 1;
    objDir.ubParm_PARM_UT2  = 1;
    objDir.ubParm_UTREACHED = 1;
    return;
}

//*********************************************************************
//
//  Funktion    : uint8_t Hs2MessageHandler( void )
//  Parameter   : Zustand, 0 für normale Abarbeitung
//  Return      : Signal
//
//  Bearbeitung eingehender Kommandos
//
//*********************************************************************

static uint8_t Hs2MessageHandler(uint8_t ubNewState)
{
    static uint8_t ubState = 0;
    uint8_t        ubSignal;

    ubSignal = MC_SIGNAL_NOP; // Vorbelegen

    switch (ubNewState)
    {
    case 0:
        break;
    case 1:

        ubState = 0;
        break;

    default:
        ubState = 0;
        break;
    }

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

    case HS2_MSG_PROCESS_DATA: // Gültiges RX Telegramm verarbeiten

        switch (ubComBuffer[0]) // Byte 0: ist der Command Request
        {
        case HS2_REQ_WRITE_1BYTE: // Schreibe 1 Byte

            // Es dürfen nur Kommandos geschrieben werden!
            //
            if (ubComBuffer[1] > 0x04)
            {
                ubComBuffer[0] = HS2_ACK_ERROR; // Zugriff auf Variablen Zurückweisen
                ubState        = HS2_MSG_TX_ACK;
                break;
            }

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
                if (!HS2ParameterCheck())  // Wurden Parameter geändert ?
                    mHS2_SET_FLAG0_PARMOK; // Parameter o.k.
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

                        ubSignal = MC_SIGNAL_NOP; // Kommando gibt es hier nicht!
                        break;

                    case HS2_CMD_SEEK: // Kommando: SEEK

                        ubSignal = MC_SIGNAL_NOP; // Kommando gibt es hier nicht!
                        break;

                    case HS2_CMD_PUNCH: // Kommando: PUNCH

                        ubSignal = MC_SIGNAL_PUNCH;
                        break;

                    case HS2_CMD_FORM: // Kommando: FORM

                        ubSignal = MC_SIGNAL_FORM;
                        if (objDir.ubParm_PARM0 == 1)
                            ubSignal = MC_SIGNAL_FORM_END;
                        break;

                    case HS2_CMD_JOG: // Kommando: JOG

                        ubSignal = MC_SIGNAL_NOP; // Kommando gibt es hier nicht!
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

                    case HS2_CMD_UNLOCK:

                        ubSignal = MC_SIGNAL_UNLOCK; // Kommando: UNLOCK!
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

    // Reset Behandlung
    if (ubSignal == MC_SIGNAL_RESET)
    {
        ubComBuffer[3] = (ubComBuffer[0] ^ ubComBuffer[1] ^ ubComBuffer[2]);
        mASY232_SET_INDEX_COM(4);
        mASY232_SET_TX_FLAG;
        while (mASY232_GET_TX_FLAG)
            ;
        ubState = HS2_MSG_WAIT_REC;
    }

    return (ubSignal); // Neues Signal oder NOP
}

//*********************************************************************
//
//  Funktion    : uint8_t Hs2WriteData( void )
//  Parameter   : -
//  Return      : 0 O.K. 1 Adresse wurde nicht gefunden
//
//  Datum in Objectliste eintragen
//
//*********************************************************************

static uint8_t Hs2WriteData()
{
    if (ubComBuffer[1] > HS2_MAX_OBJECTS)
        return 1;
    *(&objDir.ubParm_CMD0 + ubComBuffer[1]) = ubComBuffer[2];

    return 0;
}

//*********************************************************************
//
//  Funktion    : uint8_t Hs2ReadData( void )
//  Parameter   : -
//  Return      : 0 O.K. 1 Adresse wurde nicht gefunden
//
//  Datum aus Objectliste lesen
//
//*********************************************************************

static uint8_t Hs2ReadData()
{
    if (ubComBuffer[1] > HS2_MAX_OBJECTS)
        return 1;
    ubComBuffer[2] = *(&objDir.ubParm_CMD0 + ubComBuffer[1]);

    return 0;
}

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
    objDir.ubParm_MODE = SwitchXBit_getValue(4);
    ubDilSwitch        = objDir.ubParm_MODE;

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
static void Hs2ReadAIN0(void)
{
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
    //        objDir.uwParm_RAMPOS = uwBuf[0] + uwBuf[1] + uwBuf[2] + uwBuf[3]; // Gleitender
    //        Mittelwert
    //    }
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

    //    if (   mHS2_GET_DIN_UDSEL && ! mHS2_GET_DIN_UDSEL_OLD ) // Lo-Hi auf UDSEL Hier nicht
    //    wegen Niederhalter!
    //        ubSig = MC_SIGNAL_SEEK_UD_POS2;

    //    if ( ! mHS2_GET_DIN_UDSEL && mHS2_GET_DIN_UDSEL_OLD )   // Hi-Lo auf UDSEL
    //        ubSig = MC_SIGNAL_SEEK_UD_POS1;

    if (mHS2_GET_DIN_START1 && !mHS2_GET_DIN_START1_OLD) // Punch
    {
        ubSig = MC_SIGNAL_PUNCH;    // Cylce Type 0: Punch
        mHS2_SET_HS2_FLAG_PUNCHREQ; // Request speichern
    }

    if (mHS2_GET_DIN_START2 && !mHS2_GET_DIN_START2_OLD) // Lo-Hi auf START2
    {
        ubSig = MC_SIGNAL_FORM;    // Cylce Type : Mark
        mHS2_SET_HS2_FLAG_FORMREQ; // Request speichern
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

    if (!mTIMER_GET_TMR1RUN && objDir.ubParm_BOOSTREQ)
    {
        switch (objDir.ubParm_BOOSTREQ)
        {
        case HS2_BOOST_REQ0:

            mHS2_CLR_BOOSTREQ_0;
            BOOST0 = 1;
            break;

        case HS2_BOOST_REQ1:

            mHS2_CLR_BOOSTREQ_1;
            BOOST1 = 1;
            break;

        case HS2_BOOST_REQ2:

            mHS2_CLR_BOOSTREQ_2;
            BOOST2 = 1;
            break;

        case HS2_BOOST_REQ3:

            mHS2_CLR_BOOSTREQ_3;
            BOOST3 = 1;
            break;

        default:

            objDir.ubParm_BOOSTREQ = 0;
            break;
        }
        ubTimer1 = objDir.ubParm_PARM_BOOST;
        mTIMER_SET_TMR1RUN;
    }

    //    enable_interrupts(GLOBAL); // P0047-01/Bra
}

//--------------------------------------------------------------------------------
//
//  Funktion    : void HS2ParameterCheck( void )
//  Parameter   : Daten in objDir.ubParm_xxxx
//  Return      : 0 - O.k.
//                1 - Parameter Fehler
//
// Alle Positionen: 0..4095
// OT / UT Schaltabstände: > 0
// OT :! POS2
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

    return (0);
}

//------------------------------ Ende:HS2.C -------------------------------------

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
            BOOST0 = 0;         // Und Booster ausmachen
            BOOST1 = 0;
            BOOST2 = 0;
            BOOST3 = 0;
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
    }
}

//---------------- Ende: TIMER.C ----------------------------------------

//----------------------------------------------------------------------
//
// Modul    : Asy232.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Routienen für serielle schnittstelle
//
// Datum    : 27.06.02/Hai (in Arbeit)
//            Version für PIC16F874
//
// Datim    : 31.02.02/Bra
//            Vernünftige Kommetare
//
//----------------------------------------------------------------------

// */

//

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
    //    uint8_t ubRet;
    //
    //    trisc6 = 0;   // PORT C6 = TXD
    //    trisc7 = 1;   // PORT C7 = RXD
    //    TXSTA = 0x22; // 8 Bit, TXen, Async, Low Baud, TXempty
    //    RCSTA = 0x90; // Receive 8 Bit
    //
    //    ubRet = 0;
    //
    //    switch (ubBaudrate)
    //    {
    //    case 0:
    //        SPBRG = 0xFF; // Baudrate = 1200
    //        break;
    //    case 1:
    //        SPBRG = 0x20; // Baudrate = 9600
    //        break;
    //    case 2:
    //        SPBRG = 0x0F; // Baudrate = 19200
    //        break;
    //    case 3:
    //        SPBRG = 0x07; // Baudrate = 38400
    //        break;
    //    default:
    //        ubRet = 1; // Parameter-Fehler !!!
    //        break;
    //    }
    //    RCREG = 0; /*Empfangsregister löschen*/
    //
    // #ifdef NEVER
    // Ursprünglich:
    //    if (ubRet == 0)
    //        mASY232_AKTIVATE_RX;
    //
    // Aber:
    // #define mASY232_AKTIVATE_RX spen = 1;
    //    oerr = 0;
    //    ferr = 0;
    //    cren = 1;
    //    txen = 0;
    //    rcie = 0;
    //    rcif = 0 das ergibt dann UNGEWOLLT und FEHLERHAFT : if (ubRet == 0) spen = 1;
    //    oerr = 0;
    //    ... rcif = 0;
    //    Richtige Lösung
    //        : mit Klammerung !!!Das Macro mASY232_AKTIVATE_RX ist nicht nebenwirkungsfrei
    //        definiert !!!
    // #endif
    //          if (ubRet == 0)
    //    {
    //        mASY232_AKTIVATE_RX;
    //    }
    //    return (ubRet);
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
static uint8_t Asy232comHandler(void)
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
                                  //        X301_YellowOn();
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
        BOOST0 = 0;
        BOOST1 = 0;
        BOOST2 = 0;
        BOOST3 = 0;
        switch (objDir.ubParm_STATUS1)
        {
        case 11:
            mHS2_SET_DOUT_SCODE_0;
            break;
        case 12:
            mHS2_SET_DOUT_SCODE_1;
            break;
        case 21:
            mHS2_SET_DOUT_SCODE_0;
            break;
        case 22:
            mHS2_SET_DOUT_SCODE_1;
            break;
        default:
            break;
        }
        break;

    case MC_CYCLE_BASIC_UNLOCKED: // Alles aus

        mHS2_CLR_DOUT0_VALVES;
        BOOST0 = 0;
        BOOST1 = 0;
        BOOST2 = 0;
        BOOST3 = 0;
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

        default:

            break;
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
                mHS2_CLR_DOUT_L1_NH;
                mHS2_CLR_DOUT_L2_NH;
                mHS2_CLR_DOUT_L2_UP;
                mHS2_SET_FLAG0_HOMEOK;               // Erfolg merken
                mHS2_SET_STATUS1(HS2_STATUS1_NOERR); // Status
                mHS2_SET_DOUT_READY;
            }
            else
            {
                mHS2_SET_DOUT_L1_NH;
                mHS2_SET_DOUT_L2_NH;
                mHS2_SET_DOUT_L2_UP;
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
        mHS2_SET_HS2_FLAG_ACK_BUSY;                // Busy Flag setzen
        mHS2_SET_STATUS0(MC_CYCLE_PUNCH);          // Neuer Status
        mHS2_CLR_DOUT_READY;                       // Zyklus aktiv
        mHS2_CLR_HS2_FLAG_NH;                      // Niederhalter nicht entlastet
        mHS2_SET_DOUT_L1_NH;                       // Niederhalter runter
        mHS2_SET_BOOSTREQ_2;                       // und Schnellerregen
        uwTimer2 = 50;                             // Zeitverzögerung für Stössel down 50ms
        mTIMER_SET_TMR2RUN;                        // Timer starten
        uwTimer3 = 5000;                           // Timeoutcounter vorbelegen 5000 ms Global 5s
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

        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;                // und Schnellerregen
        mMC_SET_STATE(MC_STATE_PUNCH_DOWN); // Nächster Zustand
        break;

    case MC_CYCLE_PUNCH_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mHS2_SET_DOUT_L2_UP;              // L2 UP vorerregen
            mMC_SET_STATE(MC_STATE_PUNCH_UT); // Nächster Zustand
        }
        if (mHS2_GET_MODE4)
        {
            if (mHS2_GET_DIN_NH_OLD && !mHS2_GET_DIN_NH)
            {
                if (!mHS2_GET_HS2_FLAG_NH)
                {
                    mHS2_CLR_DOUT_L1_NH;  // Niederhalter hoch
                    mHS2_SET_HS2_FLAG_NH; // Niederhalter schon entlastet
                }
            }
        }
        if (mHS2_GET_MODE3 || mHS2_GET_MODE5)
        {
            if (mHS2_GET_DIN_NH)
            {
                if (!mHS2_GET_HS2_FLAG_NH)
                {
                    mHS2_SET_DOUT_L2_NH;  // Niederhalter hoch
                    mHS2_SET_BOOSTREQ_3;  // und Schnellerregen
                    mHS2_SET_HS2_FLAG_NH; // Niederhalter schon entlastet
                }
            }
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_UT:

        if (mHS2_GET_MODE4)
        {
            if (mHS2_GET_DIN_NH_OLD && !mHS2_GET_DIN_NH)
            {
                if (!mHS2_GET_HS2_FLAG_NH)
                {
                    mHS2_CLR_DOUT_L1_NH;  // Niederhalter hoch
                    mHS2_SET_HS2_FLAG_NH; // Niederhalter schon entlastet
                }
            }
        }
        if (mHS2_GET_MODE3 || mHS2_GET_MODE5)
        {
            if (mHS2_GET_DIN_NH)
            {
                if (!mHS2_GET_HS2_FLAG_NH)
                {
                    mHS2_SET_DOUT_L2_NH;  // Niederhalter hoch
                    mHS2_SET_BOOSTREQ_3;  // und Schnellerregen
                    mHS2_SET_HS2_FLAG_NH; // Niederhalter schon entlastet
                }
            }
        }

        if (mHS2_GET_DIN_UT) // UT erreicht ?
        {
            mHS2_CLR_DOUT_L1_DOWN; // L1 aus ( hoch )
            if (!mHS2_GET_HS2_FLAG_NH)
            {
                mHS2_SET_DOUT_L2_NH; // Niederhalter hoch
                mHS2_SET_BOOSTREQ_3; // und Schnellerregen
            }
            mMC_SET_STATE(MC_STATE_PUNCH_UP); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_UP:

        if (mHS2_GET_MODE4)
        {
            if (mHS2_GET_DIN_NH_OLD && !mHS2_GET_DIN_NH)
            {
                if (!mHS2_GET_HS2_FLAG_NH)
                {
                    mHS2_CLR_DOUT_L1_NH;  // Niederhalter Hochdruck aus
                    mHS2_CLR_DOUT_L2_NH;  // Niederhalter Niederdruck aus
                    mHS2_SET_HS2_FLAG_NH; // Niederhalter schon entlastet
                }
            }
        }

        if (!mHS2_GET_DIN_UT && !mHS2_GET_MODE5) // UT verlassen ? P0047-88 / 31.03.05/Hai
        {
            mHS2_CLR_DOUT_L1_NH; // Niederhalter Hochdruck aus
        }

        if (mHS2_GET_DIN_OT) // OT erreicht ?
        {
            mHS2_CLR_HS2_FLAG_PUNCHREQ; // Request Flag löschen
            mHS2_SET_DOUT_READY;        // Ready ausgeben
            mHS2_CLR_DOUT0_VALVES;      // Alles aus
            mHS2_CLR_HS2_FLAG_NH;
            mMC_SET_STATE(MC_STATE_PUNCH_READY); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
        }
        break;

    case MC_CYCLE_PUNCH_READY:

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

        mHS2_SET_HS2_FLAG_ACK_BUSY;               // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_FORM);          // Status = Prägen
        mHS2_CLR_DOUT0_VALVES;                    // Alle Ventuile aus
        mHS2_CLR_DOUT_READY;                      // Zyklus aktiv
        mHS2_SET_DOUT_L1_NH;                      // Niederhalter runter
        mHS2_SET_BOOSTREQ_2;                      // und Schnellerregen
        uwTimer2 = 50;                            // Zeitverzögerung für Stössel down
        mTIMER_SET_TMR2RUN;                       // Timer starten
        uwTimer3 = 5000;                          // Timeoutcounter vorbelegen 5000 ms Global 5s
        mTIMER_SET_TMR3RUN;                       // Timeout-Timer starten
        mMC_SET_STATE(MC_STATE_FORM_START1_WAIT); // nächster Zustand
        break;

    case MC_CYCLE_FORM_START1_WAIT:

        if (!mTIMER_GET_TMR2RUN) // Ist Verzögerungszeit abgelaufen?
        {
            mMC_SET_STATE(MC_STATE_FORM_START1); // Ja, nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_START1:

        mHS2_SET_DOUT_L1_DOWN;
        mHS2_SET_BOOSTREQ_0;               // und Schnellerregen
        mMC_SET_STATE(MC_STATE_FORM_DOWN); // Nächster Zustand
        break;

    case MC_CYCLE_FORM_DOWN:

        if (!mHS2_GET_DIN_OT) // OT verlassen?
        {
            mMC_SET_STATE(MC_STATE_FORM_UT_WAIT); // Nächster Zustand
        }

        if (!mTIMER_GET_TMR3RUN) // Timeout OT nicht verlassen
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
            break;
        }
        break;

    case MC_CYCLE_FORM_UT_WAIT:

        if (ubSignal == MC_SIGNAL_FORM_END)
        {
            mHS2_SET_DOUT_L2_NH;             // Niederhalter entlasten
            mHS2_SET_BOOSTREQ_3;             // und Schnellerregen
            uwTimer2 = 10;                   // Zeitverzögerung für
            mTIMER_SET_TMR2RUN;              // Timer starten
            uwTimer3 = 5000;                 // Timeoutcounter vorbelegen 5000 ms Global 5s
            mTIMER_SET_TMR3RUN;              // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_FORM_UT); // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_UT:

        if (!mTIMER_GET_TMR2RUN) // Zeit abgelaufen ?
        {
            mHS2_CLR_DOUT_L1_DOWN;           // Spule Down stromlos
            mHS2_SET_DOUT_L2_UP;             // Spule Up bestromen
            mMC_SET_STATE(MC_STATE_FORM_UP); // nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_UP:

        if (mHS2_GET_DIN_OT) // OT erreicht ?
        {
            mHS2_CLR_DOUT0_VALVES;              // Ausgänge aus
            mMC_SET_STATE(MC_STATE_FORM_READY); // Nächster Zustand
        }
        if (!mTIMER_GET_TMR3RUN) // Timeout?
        {
            mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
            mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
        }
        break;

    case MC_CYCLE_FORM_READY:

        mHS2_SET_DOUT_READY;             // Ready ausgeben
        mHS2_CLR_HS2_FLAG_FORMREQ;       // Request Flag löschen
        mMC_SET_STATE(MC_STATE_FORM_OT); // Fertig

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

/****************** Ende: MCYCLE.C ******************************************/

/*********************************************************************
 *
 * Modul    : Init.C
 * Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
 * Inhalt   : Routiene zur Prozessor Initialisierung
 *
 * Datum    : 02.07.02/Hai (in Arbeit)
 *            Version für PIC16F874
 *
 *********************************************************************
 */
static void HwInitPic16f874(void)
{
    //    output_d(0x08);
    //    output_b(0x00);
    //    setup_counters(RTCC_INTERNAL, RTCC_DIV_4);
    //    port_b_pullups(0);
    //
    //    set_tris_a(0xFF);
    //    set_tris_b(0xC0);
    //    set_tris_c(0xFF);
    //    set_tris_d(0x00);
    //    set_tris_e(0x07);
    //    ADCON1 = 0x85;
    //    ADCON0 = 0x81;
    //    set_timer0(8);
    //    enable_interrupts(GLOBAL);
    //    enable_interrupts(INT_TIMER0);
}

//----------------------- Ende: INIT.C ----------------------------------------

//---------------------------------------------------------------------------
//
// Modul    : P0047-89.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptprogramm
//
// Datum    : 03.05.05/Hai
//            Version für PIC16F877/A
//
// Änderung :
//
//---------------------------------------------------------------------------
// #define 16F877
//
// #define full
//
// #ifdef 16F874
// #include "16F874.h"
// #endif
//
// #ifdef 16F877
// #include "16F877.h"
// #endif
//
// #include "version.h"
// #include "asy232.h"
// #include "timer.h"
// #include "mcycle.h"
// #include "hs2.h"
// #include "selftest.h"
//
// #include "timer.c"
// #include "hs2.c"
// #include "mcycle.c"
// #include "selftest.c"
// #include "init.c"
// #include "asy232.c"
//
// #fuses HS, NOWDT, PROTECT, PUT, NOBROWNOUT, NOLVP
// #use delay(clock = 20000000) // Erlaubt Verwendung von delay()-Funktion
// #reserve 0x6D
// #reserve 0xEB : 0xF0
// #zero_ram // Alle Variablen werden NULL gesetzt

// void main(void)
//{
//
//
//     while (1) // Endlosschleife
//     {
//
//     }                               // Endlosschleife
// }

//-------------------- Ende: P0047-89.C ------------------------------------------

uint8_t GetMajorVersion_P0047_89()
{
    return HS2_FW_VERSION_MAJOR;
}
uint8_t GetMinorVersion_P0047_89()
{
    return HS2_FW_VERSION_MINOR;
}

static uint8_t ubSignal;

void Init_P0047_89()
{
    Hs2DInInit();
    Hs2DOutInit();
    SwitchXBit_init();
//    UartInit();
    Rs232_Init();

    ubSignal = 0;
    // WarmStart:
    HwInitPic16f874();                 // Initialisierung Pic
    HS2InitVariables();                // Vorbelegen
    Asy232init(ASY_BAUD_9600_8_20MHZ); // Schnittstelleninitialisierung
    Hs2ReadDINs();                     // Dip-Switch lesen
                   //    if (objDir.ubParm_MODE == 0x0F)           // Selbsttest ?
                   //        Selftest();                    // Aufruf Selbsttest Funktion
    HS2InitParameters();  // Für Parameter muß MODE schon eingelesen sein
    Hs2MessageHandler(1); // Messagehandler initialisieren

    // Lebenszeichen
    if (!ubSignal)
    {
        for (ubSignal = 0; ubSignal < 3; ubSignal++)
        {
            mHS2_SET_DOUT_READY;
            Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
                             //            DELAY_MS(250);
            HAL_Delay(250);
            mHS2_CLR_DOUT_READY;
            Hs2WriteDOUTs(); // Digitale Ausgänge schreiben
                             //            DELAY_MS(250);
            HAL_Delay(250);
        }
    }

    mHS2_SET_DOUT_NOERROR; // Bis jetzt kein Fehler ...

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmultistatement-macros"

    // Warning:
    // mMC_SET_STATE is a 2-statement macro but this if withouth braces
    // applies only for the first statement
    // We keep this obvious programming error on purpose!
    if (objDir.ubParm_MODE == 0x03)
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);

#pragma GCC diagnostic pop
}

void Loop_P0047_89()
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
    if (ubSignal == MC_SIGNAL_RESET)
    {
        // TODO: Reset
        // goto WarmStart;
    }
    McycleStateMachine(ubSignal); // Nachricht verarbeiten
    Hs2WriteDOUTs();              // Digitale Ausgänge schreiben

    Hs2GenerateBoosterSignal(); // Bearbeitung Boostausgänge
}

void Task_P0047_89()
{
    timer0_isr();
}
