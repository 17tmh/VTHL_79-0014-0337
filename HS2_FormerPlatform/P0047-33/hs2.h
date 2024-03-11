/*********************************************************************
 *
 * Modul	: HS2.H
 * Autor	: Bert Brahmer, H+L hydraulic, D71277 Rutesheim
 * Inhalt	: Hauptmodul für HS2
 *
 * Datum    : 11.11.02/Hai HS2/F1/HKE/HSE
 *
 *
 *
 *
 *
 *********************************************************************
 */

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

uint8_t ubDilSwitch;
uint8_t ubDIN0_OLD;     // Vorgänger für Flankenerkennung
uint8_t ubHS2Flags = 0; // HS2Flags.0 = ACK_BUSY
                        // HS2Flags.1 = OTTIMER
                        // HS2Flags.2 = PUNCHREQ
                        // HS2Flags.3 = FORMREQ
                        // HS2Flags.4 = SEEKFINISH
                        // HS2Flags.5 = OTCORR
                        // HS2Flags.6 = ECO_BOOST
                        // HS2Flags.7 = NO_BOOST

uint8_t ubHS2Flags2 = 0; // HS2Flags2.0 = Sart_OSC

uint8_t  ubBoostCounter;
uint8_t  ubBoostsIn2s;
uint16_t uwNoBoostTime;
uint8_t  ubQueuePrescale;
uint8_t  ubBoostQueue[50];
uint8_t  ubQueueIndex;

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

#define mHS2_SET_ENABLE_BOOSTER (ENBOOST = 0)
#define mHS2_CLR_ENABLE_BOOSTER (ENBOOST = 1)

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

// Port defines

#define DIN0 porte0
#define DIN1 porte1
#define DIN2 porte2
#define DIN3 porta4
#define DIN4 porta5
#define DIN5 portc0

#define DOUT0 portd5
#define DOUT1 portd4
#define DOUT2 portd7
#define DOUT3 portd6
#define DOUT4 portb4
#define DOUT5 portb5
#define DOUT6 portd0
#define DOUT7 portd1

#define ENBOOST portd3
#define BOOST0  portb2
#define BOOST1  portb3
#define BOOST2  portb1
#define BOOST3  portb0

#define SWITCH_BIT1 portc5
#define SWITCH_BIT2 portc4
#define SWITCH_BIT3 portc3
#define SWITCH_BIT4 portc2

static void    Hs2InitVariables();
uint8_t        Hs2MessageHandler(uint8_t);
static uint8_t Hs2WriteData();
static uint8_t Hs2ReadData();
static void    Hs2GenerateBoosterSignal();
static void    Hs2ReadDINs();
static void    Hs2WriteDOUTs();
static void    Hs2ReadAIN0();
static uint8_t Hs2GetSignal();
static uint8_t Hs2ParameterCheck();
static void    Hs2ParmSet1();
static void    Hs2ParmSet2();
