/*********************************************************************
 *
 * Modul	: HS2.H
 * Autor	: Bert Brahmer, H+L hydraulic, D71277 Rutesheim
 * Inhalt	: Hauptmodul für HS2
 *
 * Datum    : 26.02.02/Bra (in Arbeit)
 *            Programmgerüst.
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

uint8_t ubDIN0_OLD; // Vorgänger für Flankenerkennung
uint8_t ubHS2Flags; // HS2Flags.0 = ACK_BUSY
                    // HS2Flags.1 = OTTIMER
                    // HS2Flags.2 = PUNCHREQ
                    // HS2Flags.3 = FORMREQ
                    // HS2Flags.4 = SEEKFINISH
                    // HS2Flags.5 = OTCORR
                    // HS2Flags.6 = Bero
                    // HS2Flags.7 = Poti

uint8_t ubHS2Flags2 = 0; // HS2Flags2.0 = SEEKPOS1REQ
                         // HS2Flags2.1 = SEEKPOS2REQ

uint8_t  ubDilSwitch;            // MODE Schalter
uint16_t uwRS232Data;            // 16 Bit READER PUNCHER Daten
uint16_t uwRS232Checksum;        // 16 Bit XOR Checksum der READER PUNCHER Daten
uint8_t  ubHs2MsgHandlerUbState; // State Varianble für "Hs2MessageHandler"
uint8_t  ubHomeCounter;          // Nur für DEBUG P0047-70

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
#define HS2_STATUS1_SEEK_ERR      48
#define HS2_STATUS1_SEEK_OK       49

#define HS2_STATUS1_HOVER_BUSY     50 // HOVER
#define HS2_STATUS1_HOVER_TMOUT_UT 51
#define HS2_STATUS1_HOVER_TMOUT_OT 52
#define HS2_STATUS1_HOVER_OK       59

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
#define mHS2_SET_HS2_FLAG_ECO_BERO   (ubHS2Flags |= 0x40)
#define mHS2_GET_HS2_FLAG_ECO_BERO   (ubHS2Flags & 0x40)
#define mHS2_SET_HS2_FLAG_ECO_POTI   (ubHS2Flags |= 0x80)
#define mHS2_GET_HS2_FLAG_ECO_POTI   (ubHS2Flags & 0x80)

#define mHS2_GET_HS2_FLAG_SEEKPOS1REQ (ubHS2Flags2 & 0x01)
#define mHS2_SET_HS2_FLAG_SEEKPOS1REQ (ubHS2Flags2 |= 0x01)
#define mHS2_CLR_HS2_FLAG_SEEKPOS1REQ (ubHS2Flags2 &= ~0x01)
#define mHS2_GET_HS2_FLAG_SEEKPOS2REQ (ubHS2Flags2 & 0x02)
#define mHS2_SET_HS2_FLAG_SEEKPOS2REQ (ubHS2Flags2 |= 0x02)
#define mHS2_CLR_HS2_FLAG_SEEKPOS2REQ (ubHS2Flags2 &= ~0x02)
#define mHS2_GET_HS2_FLAG_HOVERREQ    (ubHS2Flags2 & 0x04)
#define mHS2_SET_HS2_FLAG_HOVERREQ    (ubHS2Flags2 |= 0x04)
#define mHS2_CLR_HS2_FLAG_HOVERREQ    (ubHS2Flags2 &= ~0x04)

#define HS2_CMD_GETDA_FWREV_MIN 0
#define HS2_CMD_GETDA_FWREV_MAJ 1

#define HS2_MODE_0  0x00
#define HS2_MODE_1  0x01
#define HS2_MODE_2  0x02
#define HS2_MODE_14 0x0E
#define HS2_MODE_15 0x0F

#define HS2_REFPOS1 180
#define HS2_REFPOS2 200

#define mHS2_GET_DOUT_F_DOWN  (ubParm_DOUT0 & 0x01)
#define mHS2_SET_DOUT_F_DOWN  (ubParm_DOUT0 |= 0x01)
#define mHS2_CLR_DOUT_F_DOWN  (ubParm_DOUT0 &= ~0x01)
#define mHS2_GET_DOUT_F_UP    (ubParm_DOUT0 & 0x02)
#define mHS2_SET_DOUT_F_UP    (ubParm_DOUT0 |= 0x02)
#define mHS2_CLR_DOUT_F_UP    (ubParm_DOUT0 &= ~0x02)
#define mHS2_GET_DOUT_S_DOWN  (ubParm_DOUT0 & 0x04)
#define mHS2_SET_DOUT_S_DOWN  (ubParm_DOUT0 |= 0x04)
#define mHS2_CLR_DOUT_S_DOWN  (ubParm_DOUT0 &= ~0x04)
#define mHS2_GET_DOUT_S_UP    (ubParm_DOUT0 & 0x08)
#define mHS2_SET_DOUT_S_UP    (ubParm_DOUT0 |= 0x08)
#define mHS2_CLR_DOUT_S_UP    (ubParm_DOUT0 &= ~0x08)
#define mHS2_GET_DOUT_DOWN_HP (ubParm_DOUT0 & 0x10)
#define mHS2_SET_DOUT_DOWN_HP (ubParm_DOUT0 |= 0x10)
#define mHS2_CLR_DOUT_DOWN_HP (ubParm_DOUT0 &= ~0x10)
#define mHS2_GET_DOUT_UT      (ubParm_DOUT0 & 0x20)
#define mHS2_SET_DOUT_UT      (ubParm_DOUT0 |= 0x20)
#define mHS2_CLR_DOUT_UT      (ubParm_DOUT0 &= ~0x20)
#define mHS2_GET_DOUT_READY   (ubParm_DOUT0 & 0x40)
#define mHS2_SET_DOUT_READY   (ubParm_DOUT0 |= 0x40)
#define mHS2_CLR_DOUT_READY   (ubParm_DOUT0 &= ~0x40)
#define mHS2_GET_DOUT_ACK                                                                          \
    (ubParm_DOUT0 & 0x80) /* P0047-70: HS2 is ready to accept data from Fanuc */
#define mHS2_SET_DOUT_ACK  (ubParm_DOUT0 |= 0x80)  /* P0047-70 */
#define mHS2_CLR_DOUT_ACK  (ubParm_DOUT0 &= ~0x80) /* P0047-70 */
#define mHS2_CLR_DOUT0_ALL (ubParm_DOUT0 = 0x00)
#define mHS2_CLR_DOUT0_VALVES                                                                      \
    mHS2_CLR_DOUT_F_DOWN;                                                                          \
    mHS2_CLR_DOUT_F_UP;                                                                            \
    mHS2_CLR_DOUT_S_DOWN;                                                                          \
    mHS2_CLR_DOUT_S_UP;                                                                            \
    mHS2_CLR_DOUT_DOWN_HP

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

#define mHS2_SET_BOOST_TIME_3_5 (ubParm_PARM_BOOST = 17)
#define mHS2_SET_BOOST_TIME_4_0 (ubParm_PARM_BOOST = 20)

#define mHS2_GET_DIN_REQ     (ubParm_DIN0 & 0x01) /* P0047-70 Fanuc wants to send new Data */
#define mHS2_GET_DIN_UDSEL   (ubParm_DIN0 & 0x02)
#define mHS2_GET_DIN_START1  (ubParm_DIN0 & 0x04)
#define mHS2_GET_DIN_START2  (ubParm_DIN0 & 0x08)
#define mHS2_GET_DIN_UNLOCK  (ubParm_DIN0 & 0x10) /* Ehemals: UT P0047-72 */
#define mHS2_GET_DIN_SELCYC0 (ubParm_DIN0 & 0x20) /* Ehemals: OT P0047-78 */

#define mHS2_GET_DIN_REQ_OLD    (ubDIN0_OLD & 0x01) /* P0047-70 Fanuc wants to send new Data */
#define mHS2_GET_DIN_UDSEL_OLD  (ubDIN0_OLD & 0x02) /* P0047-01/Bra */
#define mHS2_GET_DIN_START1_OLD (ubDIN0_OLD & 0x04) /* P0047-01/Bra */
#define mHS2_GET_DIN_START2_OLD (ubDIN0_OLD & 0x08) /* P0047-01/Bra */
#define mHS2_GET_DIN_UNLOCK_OLD (ubDIN0_OLD & 0x10) /* P0047-72/Bra */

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
void           HS2InitParameters();
uint8_t        Hs2MessageHandler(uint8_t);
static void    Hs2GenerateBoosterSignal();
static void    Hs2ReadDINs();
static void    Hs2WriteDOUTs();
static void    Hs2ReadAIN0();
static uint8_t Hs2GetSignal();
static uint8_t Hs2ParameterCheck();
static void    Hs2ParmSet1();
static void    Hs2ParmSet2();
static void    Hs2ParmSet3();
