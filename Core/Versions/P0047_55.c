#include "P0047_55.h"
#include <stdbool.h>
#include <stdint.h>
#include "stm32g0xx_hal.h"
#include "Rs232.h"
#include "Hs2DigitalIn.h"
#include "Hs2DigitalOut.h"
#include "SwitchXBit.h"
#include "Adc.h"
// #include "X301Pins.h"
#include "main.h"

#define HS2_FW_VERSION_MAJOR 47
#define HS2_FW_VERSION_MINOR 55

uint8_t GetMajorVersion_P0047_55()
{
    return HS2_FW_VERSION_MAJOR;
}
uint8_t GetMinorVersion_P0047_55()
{
    return HS2_FW_VERSION_MINOR;
}

typedef struct __packed ObjDir_t_tag
{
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

} ObjDir_t;

static ObjDir_t objDir;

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
#define MC_STATE_PUNCH_UP_1        ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_UP_1)
#define MC_STATE_PUNCH_READY       ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_READY)
#define MC_STATE_PUNCH_OT          ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_OT)
#define MC_STATE_PUNCH_TIMEOUT     ((MC_CYCLE_PUNCH << 8) | MC_CYCLE_PUNCH_TIMEOUT)

#define MC_STATE_FORM         ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_START0)
#define MC_STATE_FORM_START1  ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_START1)
#define MC_STATE_FORM_DOWN    ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_DOWN)
#define MC_STATE_FORM_UT      ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UT)
#define MC_STATE_FORM_UP0     ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UP0)
#define MC_STATE_FORM_UP      ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UP)
#define MC_STATE_FORM_UP_1    ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_UP_1)
#define MC_STATE_FORM_READY   ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_READY)
#define MC_STATE_FORM_OT      ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_OT)
#define MC_STATE_FORM_TIMEOUT ((MC_CYCLE_FORM << 8) | MC_CYCLE_FORM_TIMEOUT)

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
#define MC_CYCLE_PUNCH_UP_1        0x06 // Stanzhub hat UT wieder verlassen
#define MC_CYCLE_PUNCH_READY       0x07 // Stanzhub wird Ready ausgegeben
#define MC_CYCLE_PUNCH_OT          0x08 // Stanzhub hat OT erreicht
#define MC_CYCLE_PUNCH_TIMEOUT     0x09 // Timeout

#define MC_CYCLE_FORM_START0  0x00 // Dies sind nur Platzhalter, ist noch nicht durchdacht.
#define MC_CYCLE_FORM_START1  0x01 // Dies sind nur Platzhalter, ist noch nicht durchdacht.
#define MC_CYCLE_FORM_DOWN    0x02
#define MC_CYCLE_FORM_UT      0x03
#define MC_CYCLE_FORM_UP0     0x04
#define MC_CYCLE_FORM_UP      0x05
#define MC_CYCLE_FORM_UP_1    0x06
#define MC_CYCLE_FORM_READY   0x07
#define MC_CYCLE_FORM_OT      0x08
#define MC_CYCLE_FORM_TIMEOUT 0x09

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

uint8_t  ubTimer0 = 0;
uint8_t  ubTimer1;
uint16_t uwTimer2;
uint16_t uwTimer3;
uint16_t ubTimer1msPrescale;
uint8_t  ubTimerFlag; // ubTimerFlag.0 = TMR0RUN
                      // ubTimerFlag.1 = TMR1RUN
                      // ubTimerFlag.2 = TMR2RUN
                      // ubTimerFlag.3 = TMR3RUN
                      // ubTimerFlag.4..7 = frei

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

uint8_t ubComBuffer[4]; // Gleichzeitig RX- und TX-Buffer
uint8_t ubComCtrl;      // Bit[3..0] = Buffer Pointer
                        // Bit 4     = RX mode
                        // Bit 5     = TX mode
                        // Bit 6     = ERROR Flag

//------------ Prototypen ------------------------------------------------

uint8_t        Asy232init(uint8_t ubBaudrate);
uint8_t        Asy232getRXstatus(void);
uint8_t        Asy232rxByte(uint8_t* ubRXbyte);
uint8_t        Asy232rx4Byte(uint8_t* ubBuffer);
uint8_t        Asy232txBytes(uint8_t* ubRXstring, uint8_t ublength);
static uint8_t Asy232comHandler(void);

//------------------- Ende: ASY232.H -------------------------------------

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

uint8_t Asy232init(uint8_t ubBaudrate)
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
                                  //        X301_YellowOn();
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

// uint8_t ubParm_CMD0;    /* 00: Kommando-Code */
// uint8_t ubParm_res01;   /* 01: reserviert   */
// uint8_t ubParm_PARM0;   /* 02: Optionaler Parameter für Kommando */
// uint8_t ubParm_res03;   /* 03: reserviert   */
// uint8_t ubParm_res04;   /* 04: reserviert   */
// uint8_t ubParm_SPC_DAT; /* 05: Special data */
// uint8_t ubParm_MODE;    /* 06: Dil Switch   */
// uint8_t ubParm_FLAG0;   /* 07: FLAG0 Flags */
//                         //     FLAG0.0 = Parameter gültig
//                         //     FLAG0.1 = HOME valid
//                         //		FLAG0.2 = OT Drift Kompensations Zyklus
//                         //		FLAG0.3 = H+L Test Mode (Reserved)

// uint8_t ubParm_STATUS0;    /* 08: Status Code während Zyklusbearbeitung */
// uint8_t ubParm_STATUS1;    /* 09: Erweiterter Statuscode (z.B.: bei Fehlersituation) */
// uint16_t uwParm_RAMPOS;    /* 0A: Aktuelle Stößelposition (=AIN0 gefiltert) */
// uint8_t ubParm_DIN0;       /* 0C: Digitale Eingänge */
// uint8_t ubParm_UTREACHED;  /* 0D: Schaltabstand: PUNCH UT reached */
// uint8_t ubParm_DOUT0;      /* 0E: Digitale Ausgänge (nur Rücklesen) */
// uint8_t ubParm_BOOSTREQ;   /* 0F: BOOST Output   */
// uint16_t uwParm_POS1;      /* 10: Position:    Werkzeugwechsel     Low-Byte */
// uint16_t uwParm_POS2;      /* 12: Position:    Startlage bzw. OT       Low-Byte */
// uint16_t uwParm_POS5;      /* 14: Position:    Endlage bzw. UT     Low-Byte */
// uint16_t uwParm_POS6;      /* 16: Position:    Lage für X/Y Freigabe (READY)   Low-Bye */
// uint8_t ubParm_TIME2;      /* 18: Zeit:    Verweilzeit in UT (für Umformung) */
// uint8_t ubParm_PARM_BOOST; /* 19: Boost Time in ms */
// uint8_t ubParm_PARM_OT1;   /* 1A: Schaltabstand (Incremente) für PUNCH (def.: 40) */
// uint8_t ubParm_PARM_UT1;   /* 1B: Schaltabstand (Incremente) für PUNCH (def.: 40) */
// uint8_t ubParm_PARM_OT2;   /* 1C: Schaltabstand (Incremente) für FORM  (def.:  4) */
// uint8_t ubParm_PARM_UT2;   /* 1D: Schaltabstand (Incremente) für FORM  (def.:  4) */
// uint16_t uwParm_POS_OT;    /* 1E: Wirksamer OT  */

// Ende der Variablen, welche über die Datenleitung zugänglich sind

uint8_t ubDIN0_OLD = 0; // Vorgänger für Flankenerkennung
uint8_t ubHS2Flags = 0; // HS2Flags.0 = ACK_BUSY
                        // HS2Flags.1 = OTTIMER
                        // HS2Flags.2 = PUNCHREQ
                        // HS2Flags.3 = FORMREQ
                        // HS2Flags.4 = SEEKFINISH
                        // HS2Flags.5 = OTCORR

uint8_t ubHS2Flags2 = 0; // HS2Flags2.0 = SEEKPOS1REQ
                         // HS2Flags2.1 = SEEKPOS2REQ

uint8_t ubDilSwitch = 0;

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
#define HS2_STATUS1_SEEK_ERR      48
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
#define HS2_MODE_14 0x0E
#define HS2_MODE_15 0x0F

#define HS2_REFPOS1 180
#define HS2_REFPOS2 200

#define mHS2_GET_DOUT_F_DOWN  (objDir.ubParm_DOUT0 & 0x01)
#define mHS2_SET_DOUT_F_DOWN  (objDir.ubParm_DOUT0 |= 0x01)
#define mHS2_CLR_DOUT_F_DOWN  (objDir.ubParm_DOUT0 &= ~0x01)
#define mHS2_GET_DOUT_F_UP    (objDir.ubParm_DOUT0 & 0x02)
#define mHS2_SET_DOUT_F_UP    (objDir.ubParm_DOUT0 |= 0x02)
#define mHS2_CLR_DOUT_F_UP    (objDir.ubParm_DOUT0 &= ~0x02)
#define mHS2_GET_DOUT_S_DOWN  (objDir.ubParm_DOUT0 & 0x04)
#define mHS2_SET_DOUT_S_DOWN  (objDir.ubParm_DOUT0 |= 0x04)
#define mHS2_CLR_DOUT_S_DOWN  (objDir.ubParm_DOUT0 &= ~0x04)
#define mHS2_GET_DOUT_S_UP    (objDir.ubParm_DOUT0 & 0x08)
#define mHS2_SET_DOUT_S_UP    (objDir.ubParm_DOUT0 |= 0x08)
#define mHS2_CLR_DOUT_S_UP    (objDir.ubParm_DOUT0 &= ~0x08)
#define mHS2_GET_DOUT_DOWN_HP (objDir.ubParm_DOUT0 & 0x10)
#define mHS2_SET_DOUT_DOWN_HP (objDir.ubParm_DOUT0 |= 0x10)
#define mHS2_CLR_DOUT_DOWN_HP (objDir.ubParm_DOUT0 &= ~0x10)
#define mHS2_GET_DOUT_UT      (objDir.ubParm_DOUT0 & 0x20)
#define mHS2_SET_DOUT_UT      (objDir.ubParm_DOUT0 |= 0x20)
#define mHS2_CLR_DOUT_UT      (objDir.ubParm_DOUT0 &= ~0x20)
#define mHS2_GET_DOUT_READY   (objDir.ubParm_DOUT0 & 0x40)
#define mHS2_SET_DOUT_READY   (objDir.ubParm_DOUT0 |= 0x40)
#define mHS2_CLR_DOUT_READY   (objDir.ubParm_DOUT0 &= ~0x40)
#define mHS2_GET_DOUT_NOERROR (objDir.ubParm_DOUT0 & 0x80)
#define mHS2_SET_DOUT_NOERROR (objDir.ubParm_DOUT0 |= 0x80)
#define mHS2_CLR_DOUT_NOERROR (objDir.ubParm_DOUT0 &= ~0x80)
#define mHS2_CLR_DOUT0_ALL    (objDir.ubParm_DOUT0 = 0x00)
#define mHS2_CLR_DOUT0_VALVES                                                                      \
    mHS2_CLR_DOUT_F_DOWN;                                                                          \
    mHS2_CLR_DOUT_F_UP;                                                                            \
    mHS2_CLR_DOUT_S_DOWN;                                                                          \
    mHS2_CLR_DOUT_S_UP;                                                                            \
    mHS2_CLR_DOUT_DOWN_HP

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

#define mHS2_SET_BOOST_TIME_3_5 (objDir.ubParm_PARM_BOOST = 17)
#define mHS2_SET_BOOST_TIME_4_0 (objDir.ubParm_PARM_BOOST = 20)

#define mHS2_GET_DIN_RUN    (objDir.ubParm_DIN0 & 0x01)
#define mHS2_GET_DIN_UDSEL  (objDir.ubParm_DIN0 & 0x02)
#define mHS2_GET_DIN_START1 (objDir.ubParm_DIN0 & 0x04)
#define mHS2_GET_DIN_START2 (objDir.ubParm_DIN0 & 0x08)
#define mHS2_GET_DIN_UT     (objDir.ubParm_DIN0 & 0x10)
#define mHS2_GET_DIN_OT     (objDir.ubParm_DIN0 & 0x20)

#define mHS2_GET_DIN_UDSEL_OLD  (ubDIN0_OLD & 0x02) // P0047-01/Bra
#define mHS2_GET_DIN_START1_OLD (ubDIN0_OLD & 0x04) // P0047-01/Bra
#define mHS2_GET_DIN_START2_OLD (ubDIN0_OLD & 0x08) // P0047-01/Bra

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
// #ORG 0x0800
void HS2InitVariables(void);
// #ORG 0x0800
uint8_t Hs2MessageHandler(uint8_t);
// #ORG 0x0800
uint8_t Hs2WriteData(void);
// #ORG 0x0800
uint8_t Hs2ReadData(void);
// #ORG 0x0800
void Hs2GenerateBoosterSignal(void);
// #ORG 0x0800
void Hs2ReadDINs(void);
// #ORG 0x0800
void Hs2WriteDOUTs(void);
// #ORG 0x0800
void Hs2ReadAIN0(void);
// #ORG 0x0800
uint8_t Hs2GetSignal(void);
// #ORG 0x0800
uint8_t HS2ParameterCheck(void);
// #ORG 0x0800
void HS2ParmSet1(void);
// #ORG 0x0800
void HS2ParmSet2(void);
// #ORG 0x0800
void HS2ParmSet3(void);

//--------------------------------------------------------------------------------
// Modul    : HS2.C
// Autor    : Bert Brahmer, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptmodul für HS2
//
// Datum    : 26.02.02/Bra (in Arbeit)
//            Programmgerüst.
//
// Datum    : 14.10.03/Bra
//            Parameter ECOplus 20/30 to geändert: Überwachungsfenster auf 1 mm vergrößert
//
//--------------------------------------------------------------------------------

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

// #ORG 0x0800

void HS2InitVariables(void)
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

// #ORG 0x0800

void HS2InitParameters()
{
    mHS2_CLR_ENABLE_BOOSTER;          // Hier ausgeschaltet wegen Simulator Eingängen!!!
    objDir.ubParm_PARM_BOOST = 4 * 5; // 4 ms * 5 kHz
    ubHS2Flags               = 0;
    switch (objDir.ubParm_MODE)
    {
    case HS2_MODE_0: // ECO, BERO

        HS2ParmSet1(); // Parametersatz Nr. 1
        mHS2_SET_HS2_FLAG_ECO_BERO;
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        mHS2_SET_FLAG0_PARMOK;   // Parameter o.k.
        mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED);
        break;

    case HS2_MODE_1: // ECOplus, 20to, 50 mm Poti

        HS2ParmSet2(); // Parametersatz Nr. 2
        mHS2_SET_HS2_FLAG_ECO_POTI;
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_2: // ECOplus, 30to, 50 mm Poti

        HS2ParmSet3(); // Parametersatz Nr. 3
        mHS2_SET_HS2_FLAG_ECO_POTI;
        mHS2_SET_ENABLE_BOOSTER; // Hier EIN-geschaltet - default mode
        break;

    case HS2_MODE_14: // ECOplus, 20to, 50 mm Poti

        HS2ParmSet2(); // Parametersatz Nr. 2
        mHS2_SET_HS2_FLAG_ECO_POTI;
        mHS2_CLR_ENABLE_BOOSTER; // Hier AUS-geschaltet - default mode
        break;

    default:

        HS2ParmSet1();           // Parametersatz Nr. 1
        mHS2_CLR_ENABLE_BOOSTER; // Hier AUSgeschaltet wegen Simulator Eingängen!!!
        break;
    }
    ubDIN0_OLD          = 0;
    objDir.ubParm_DOUT0 = 0;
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
//	Meßsystem: BERO
//
//*********************************************************************

// #ORG 0x0800

void HS2ParmSet1(void)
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
//  Funktion    : void HS2ParmSet2( void)
//  Parameter   : -
//  Return      : -
//
//  Parametersatz Nr. 2 wird aktiviert
//
//  ECOplus, 20to
//	Meßsystem: 100 % Hub = 50 mm
//
//*********************************************************************

// #ORG 0x0800

void HS2ParmSet2(void)
{
    objDir.ubParm_PARM_OT1 = 154; // 1,7 mm
    objDir.ubParm_PARM_UT1 = 82;  // 1,0 mm
    objDir.ubParm_PARM_OT2 = 100; // 1,2 mm P0047-53 beachte Skalierungen in BASIC_READY und SEEK !
    objDir.ubParm_PARM_UT2 = 100; // 1,2 mm P0047-53 beachte Skalierungen in BASIC_READY und SEEK !

    objDir.uwParm_POS1  = 240; //  3 mm unter Anschlag
    objDir.uwParm_POS2  = 400; //  5 mm unter Anschlag
    objDir.uwParm_POS5  = 800; // 10 mm unter Anschlag
    objDir.uwParm_POS6  = 480; //  6 mm unter Anschlag
    objDir.ubParm_TIME2 = 100; // 100 ms

    return;
}

//*********************************************************************
//
//  Funktion    : void HS2ParmSet3( void)
//  Parameter   : -
//  Return      : -
//
//  Parametersatz Nr. 3 wird aktiviert
//
//  ECOplus, 30to
//	Meßsystem: 100 % Hub = 50 mm
//
//*********************************************************************

// #ORG 0x0800

void HS2ParmSet3(void)
{
    objDir.ubParm_PARM_OT1 = 154; // 1,7 mm
    objDir.ubParm_PARM_UT1 = 98;  // 1,2 mm
    objDir.ubParm_PARM_OT2 = 100; // 1,2 mm P0047-53 beachte Skalierungen in BASIC_READY und SEEK !
    objDir.ubParm_PARM_UT2 = 100; // 1,2 mm P0047-53 beachte Skalierungen in BASIC_READY und SEEK !

    objDir.uwParm_POS1  = 240; //  3 mm unter Anschlag
    objDir.uwParm_POS2  = 400; //  5 mm unter Anschlag
    objDir.uwParm_POS5  = 800; // 10 mm unter Anschlag
    objDir.uwParm_POS6  = 480; //  6 mm unter Anschlag
    objDir.ubParm_TIME2 = 100; // 100 ms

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

// #ORG 0x0800

uint8_t Hs2MessageHandler(uint8_t ubNewState)
{
    static uint8_t ubState = 0;
    uint8_t        ubSignal;

    switch (ubNewState)
    {
    case 0:
        break;
    case 1:
        ubState = HS2_MSG_INIT;
        break;
    default:
        ubState = HS2_MSG_INIT;
        break;
    }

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
                if (HS2ParameterCheck() == 0) // Parameter o.k. ?
                    mHS2_SET_FLAG0_PARMOK;    // Ja
                else
                    mHS2_CLR_FLAG0_PARMOK; // Nein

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

                        if (mHS2_GET_HS2_FLAG_ECO_POTI)
                        {
                            if (objDir.ubParm_PARM0 == 0)
                                ubSignal = MC_SIGNAL_SEEK_UD_POS1;
                            else if (objDir.ubParm_PARM0 == 1)
                                ubSignal = MC_SIGNAL_SEEK_UD_POS2;
                            else
                                ubSignal = MC_SIGNAL_NOP; // Fehlerbehandlung ???
                        }
                        else
                        {
                            ubSignal = MC_SIGNAL_NOP; // Funktion nur mit Poti
                        }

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

    return (ubSignal); // Neues Sognal oder NOP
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

// #ORG 0x0800

uint8_t Hs2WriteData()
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

// #ORG 0x0800

uint8_t Hs2ReadData()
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

//*********************************************************************
//
//  Funktion    : void Hs2ReadDINs( void )
//  Parameter   : -
//  Return      : -
//
//  Digitale Eingänge lesen und im Processabbild abspeichern
//
//*********************************************************************

// #ORG 0x0800

void Hs2ReadDINs(void)
{
    // Dil-Switch einlesen
    ubDilSwitch = SwitchXBit_getValue(4);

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

// #ORG 0x0800

void Hs2WriteDOUTs(void)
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
    //
    //    if (ubParm_DOUT0 & 0x04)
    //        Hs2DOut_SetOutput(2, LEVEL_HIGH);
    //    else
    //        Hs2DOut_SetOutput(2, LEVEL_LOW);
    //
    //    if (ubParm_DOUT0 & 0x08)
    //        Hs2DOut_SetOutput(3, LEVEL_HIGH);
    //    else
    //        Hs2DOut_SetOutput(3, LEVEL_LOW);
    //
    //    if (ubParm_DOUT0 & 0x10)
    //        Hs2DOut_SetOutput(4, LEVEL_HIGH);
    //    else
    //        Hs2DOut_SetOutput(4, LEVEL_LOW);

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

// #ORG 0x0800

void Hs2ReadAIN0(void)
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

// #ORG 0x0800

uint8_t Hs2GetSignal(void)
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
        ubSig = MC_SIGNAL_FORM;    // Cylce Type : Mark
        mHS2_SET_HS2_FLAG_FORMREQ; // Request speichern
    }

    if (!mHS2_GET_DIN_START2 && mHS2_GET_DIN_START2_OLD) // Lo-Hi auf START2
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

// #ORG 0x0800

void Hs2GenerateBoosterSignal(void)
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

            //            case HS2_BOOST_REQ2:                  // HKL/ECO

            //                mHS2_CLR_BOOSTREQ_2;
            //                BOOST2 = 1;
            //                break;

            //            case HS2_BOOST_REQ3:

            //                mHS2_CLR_BOOSTREQ_3;
            //                BOOST3 = 1;
            //                break;

        default:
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
//
// 15.10.03/Bra
//
// OT2 - OT1    min. 2 mm
// UT - OT2     min. 3 mm
// READY - OT2  min. 1 mm
// UT - READY   min. 1,5 mm
//
//--------------------------------------------------------------------------------

// #ORG 0x0800

uint8_t HS2ParameterCheck()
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
    case HS2_MODE_0: // ECO, BERO

        return (0); // O.k.
        break;

    case HS2_MODE_1:  // ECOplus, 20to, 50 mm Poti
    case HS2_MODE_2:  // ECOplus, 30to, 50 mm Poti
    case HS2_MODE_14: // ECOplus, 20to, 50 mm Poti, Ohne Boost

        if (objDir.uwParm_POS2 - objDir.uwParm_POS1 < 160) // OT2 - OT1: Min 2 mm
            return (1);
        if (objDir.uwParm_POS5 - objDir.uwParm_POS2 < 240) // Hublänge: Min 3 mm
            return (1);
        if (objDir.uwParm_POS6 - objDir.uwParm_POS2 < 80) // Ready: Min 1 mm vor OT
            return (1);
        if (objDir.uwParm_POS5 - objDir.uwParm_POS6 < 120) // Ready: Min 1.5 mm über UT
            return (1);

        break;

    default:

        break;
    }

    return (0);
}

//------------------------------ Ende:HS2.C -------------------------------------

/*********************************************************************
 *
 * Modul    : Init.C
 * Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
 * Inhalt   : Routiene zur Prozessor Initialisierung
 *
 * Datum    : 02.07.02/Hai (in Arbeit)
 *            Version für PIC16F877
 *
 *********************************************************************
 */

#ifdef F877

#SEPARATE

#endif

void HwInitPic16f877(void)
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

#ifdef F877
#ORG 0x1000
#endif
void McycleStateMachine(uint8_t ubSignal); // Nur diese Funktion wird von main aufgerufen
#ifdef F877
#ORG 0x1000
#endif
void McycleBasicStateMachine(uint8_t ubSignal); // Grundzustand
#ifdef F877
#ORG 0x1000
#endif
void McyclePunchStateMachine(uint8_t ubSignal); // Stanzhub
#ifdef F877
#ORG 0x1000
#endif
void McycleFormStateMachine(uint8_t ubSignal); // Umformhub
#ifdef F877
#ORG 0x1000
#SEPARATE
#endif
void McycleHomeStateMachine(uint8_t ubSignal); // Home
#ifdef F877
#ORG 0x1000
#SEPARATE
#endif
void McycleSeekStateMachine(uint8_t ubSignal); // Position anfahren
#ifdef F877
#ORG 0x1000
#SEPARATE
#endif
void McycleJogStateMachine(uint8_t ubSignal); // Joggen

/******************* Ende: MCYCLE.H *********************************************************/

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

#define BERO
#define POTI

// #ORG 0x1000

void McycleStateMachine(uint8_t ubSignal)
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

        if (mHS2_GET_HS2_FLAG_ECO_POTI)
        {
            if (ubSignal == MC_SIGNAL_PUNCH)
            {
                mMC_SET_STATE(MC_STATE_PUNCH);
            }
            else if (ubSignal == MC_SIGNAL_FORM)
            {
                mMC_SET_STATE(MC_STATE_FORM);
            }
            else
            {
                McycleSeekStateMachine(ubSignal);
            }
        }
        break;

    case MC_CYCLE_PUNCH: // PUNCH: Stanzzyklus läuft

        McyclePunchStateMachine(ubSignal);
        break;

    case MC_CYCLE_FORM: // FORM: Prägezyklus läuft

        McycleFormStateMachine(ubSignal);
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

#ifdef F877

#ORG 0x1000

#endif

void McycleBasicStateMachine(uint8_t ubSignal)
{
    uint8_t ubTmp1, ubTmp2;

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
        BOOST0 = 0;
        BOOST1 = 0;
        BOOST2 = 0;
        BOOST3 = 0;
        break;

    case MC_CYCLE_BASIC_UNLOCKED: // Alles aus

        mHS2_CLR_DOUT0_VALVES;
        BOOST0 = 0;
        BOOST1 = 0;
        BOOST2 = 0;
        BOOST3 = 0;

        if (mHS2_GET_FLAG0_PARMOK && mHS2_GET_FLAG0_HOMEOK) // Unlocked = HOME hat stattgefunden
        {
            mMC_SET_STATE(MC_STATE_BASIC_READY); // Dann bei guten parameter auch READY
        }
        else
        {
            if (mHS2_GET_HS2_FLAG_ECO_BERO) // wenn Bero => Home
            {
                mMC_SET_STATE(MC_STATE_HOME); // und Home
            }
        }

        switch (ubSignal)
        {
        case MC_SIGNAL_HOME:

            mMC_SET_STATE(MC_STATE_HOME);
            break;

        case MC_SIGNAL_SEEK_UD_POS1:

            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                objDir.uwParm_POS_OT = objDir.uwParm_POS1; // Position 1 als OT
                mMC_SET_STATE(MC_STATE_SEEK);              // SEEK starten
            }
            break;

        case MC_SIGNAL_SEEK_UD_POS2:

            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                objDir.uwParm_POS_OT = objDir.uwParm_POS2; // Position 2 als OT
                mMC_SET_STATE(MC_STATE_SEEK);              // SEEK starten
            }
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

        case MC_SIGNAL_SEEK_UD_POS1:

            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                objDir.uwParm_POS_OT = objDir.uwParm_POS1; // Position 1 als OT
                mMC_SET_STATE(MC_STATE_SEEK);              // SEEK starten
            }
            break;

        case MC_SIGNAL_SEEK_UD_POS2:

            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                objDir.uwParm_POS_OT = objDir.uwParm_POS2; // Position 2 als OT
                mMC_SET_STATE(MC_STATE_SEEK);              // SEEK starten
            }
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
        //	- RAMPOS > POS6
        //
        if (mHS2_GET_FLAG0_PARMOK && mHS2_GET_FLAG0_HOMEOK) // Wenn parameter gültig ?
        {
            if (mHS2_GET_HS2_FLAG_ECO_POTI)
            {
                if (!objDir.uwParm_POS_OT)
                {
                    objDir.uwParm_POS_OT = objDir.uwParm_POS1;
                }
                ubTmp1 = objDir.ubParm_PARM_OT2 + (objDir.ubParm_PARM_OT2 >> 1);
                ubTmp2 = objDir.ubParm_PARM_UT2 + (objDir.ubParm_PARM_UT2 >> 1);
                if ((objDir.uwParm_RAMPOS <= (objDir.uwParm_POS_OT - (uint16_t)ubTmp2)) ||
                    (objDir.uwParm_RAMPOS >= (objDir.uwParm_POS_OT + (uint16_t)ubTmp1)))
                {
                    mMC_SET_STATE(MC_STATE_SEEK); // SEEK starten
                }
                if (objDir.uwParm_RAMPOS <= objDir.uwParm_POS6)
                {
                    mHS2_SET_DOUT_READY;
                }
                else
                {
                    mHS2_CLR_DOUT_READY;
                }
            }

            if (mHS2_GET_HS2_FLAG_ECO_BERO)
            {
                if (mHS2_GET_DIN_OT) // OT
                {
                    mHS2_SET_DOUT_READY;
                }
                else
                {
                    mHS2_CLR_DOUT_READY;
                    mMC_SET_STATE(MC_STATE_HOME);
                }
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

#ifdef F877

#ORG 0x1000

#endif

void McyclePunchStateMachine(uint8_t ubSignal)
{
    static uint8_t ubBoostTimeOld = 0;

#ifdef poti
    if (mHS2_GET_HS2_FLAG_ECO_POTI)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_PUNCH_START0:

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
            mHS2_SET_DOUT_F_DOWN;                      // Spule Fast Down bestromen
            mHS2_SET_BOOSTREQ_0;                       // und Schnellerregen
            uwTimer2 = 10;                             // Zeitverzögerung für Vorerregung 10 ms
            mTIMER_SET_TMR2RUN;                        // Timer starten
            uwTimer3 = 5000;                           // Timeoutcounter vorbelegen 5000 ms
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
                mHS2_SET_DOUT_F_UP;                 // Spule Fast Up vorerregen
                mMC_SET_STATE(MC_STATE_PUNCH_DOWN); // Ja => weiter
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_DOWN:

            // Signal setzen

            if (objDir.uwParm_RAMPOS >
                objDir.uwParm_POS5 - (uint16_t)objDir.ubParm_PARM_UT1) // UT erreicht ?
            {
                mHS2_SET_DOUT_UT;                 // Signal setzen
                mHS2_CLR_DOUT_F_DOWN;             // Spule Fast Down stromlos
                mHS2_SET_BOOSTREQ_1;              // Spule Fast Up schnellerregen
                uwTimer2 = 3;                     // Zeitverzögerung für UT verlassen
                mTIMER_SET_TMR2RUN;               // Timer starten
                mMC_SET_STATE(MC_STATE_PUNCH_UT); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_UT:

            if (!mTIMER_GET_TMR2RUN)
            {
                if (objDir.uwParm_RAMPOS <
                    objDir.uwParm_POS5 - (uint16_t)objDir.ubParm_PARM_UT1) // UT verlassen ?
                {
                    mMC_SET_STATE(MC_STATE_PUNCH_UP); // Nächster Zustand
                }
                if (!mTIMER_GET_TMR3RUN) // Timeout?
                {
                    mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
                    mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
                }
            }
            break;

        case MC_CYCLE_PUNCH_UP:

            if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6) // Ready Fenster erreicht ?
            {
                mHS2_CLR_HS2_FLAG_PUNCHREQ;          // Request Flag löschen
                mHS2_SET_DOUT_READY;                 // Ready ausgeben
                mHS2_CLR_DOUT_UT;                    // UT Signal rücksetzen
                mMC_SET_STATE(MC_STATE_PUNCH_READY); // Nächster Zustand
            }
            if (objDir.uwParm_RAMPOS <
                objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT1) // OT Fenster erreicht ?
            {
                mHS2_CLR_DOUT_F_UP;                        // Spule Fast Up stromlos
                ubBoostTimeOld = objDir.ubParm_PARM_BOOST; // Alte Boostzeit sichern
                mHS2_SET_BOOST_TIME_3_5;                   // Boostzeit 3.5 sek.
                mHS2_SET_BOOSTREQ_0;                       // L Down Schnellerregen
                mMC_SET_STATE(MC_STATE_PUNCH_UP_1);        // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_UP_1:

            if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6) // Ready Fenster erreicht ?
            {
                mHS2_CLR_HS2_FLAG_PUNCHREQ;       // Request Flag löschen
                mHS2_SET_DOUT_READY;              // Ready ausgeben
                mHS2_CLR_DOUT_UT;                 // UT Signal rücksetzen
                uwTimer2 = 15;                    // TIMEOUT COUNTER vorbelegen 4ms
                mTIMER_SET_TMR2RUN;               // TIMEOUT COUNTER starten
                mMC_SET_STATE(MC_STATE_PUNCH_OT); // Nächster Zustand
            }

            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }

            break;

        case MC_CYCLE_PUNCH_READY:

            if (objDir.uwParm_RAMPOS <
                objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT1) // OT erreicht ?
            {
                mHS2_CLR_DOUT_F_UP;                        // Spule Fast Up stromlos
                ubBoostTimeOld = objDir.ubParm_PARM_BOOST; // Alte Boostzeit sichern
                mHS2_SET_BOOST_TIME_3_5;                   // Boostzeit 3.5 sek.
                mHS2_SET_BOOSTREQ_0;                       // L Down Schnellerregen  zum Stop
                uwTimer2 = 15;                             // TIMEOUT COUNTER vorbelegen 4ms
                mTIMER_SET_TMR2RUN;                        // TIMEOUT COUNTER starten
                mMC_SET_STATE(MC_STATE_PUNCH_OT);
            }

            if (ubSignal == MC_SIGNAL_PUNCH) // Signal für Neustart?
            {
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
                mMC_SET_STATE(MC_STATE_PUNCH);             // Gleich wieder starten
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
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
                mMC_SET_STATE(MC_STATE_PUNCH);             // Gleich wieder starten
            }
            else
            {
                if (!mTIMER_GET_TMR2RUN)
                {
                    objDir.ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
                    mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_OK);    // Status
                    mHS2_CLR_HS2_FLAG_ACK_BUSY;                // Nicht mehr Busy
                    mHS2_SET_STATUS0(MC_CYCLE_BASIC);          // Neuer Status
                    mTIMER_CLR_TMR3RUN;                        // TIMER wieder freigeben
                    mMC_SET_STATE(MC_STATE_BASIC_READY);
                }
            }
            break;

        case MC_CYCLE_PUNCH_TIMEOUT:

            // STATUS1 wurde bereits gesetzt, je nach Ursache !
            objDir.ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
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
#endif

#ifdef BERO

    if (mHS2_GET_HS2_FLAG_ECO_BERO)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_PUNCH_START0:

            mHS2_CLR_HS2_FLAG_PUNCHREQ;               // Request Flag löschen
            mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_BUSY); // Status

            if (!mHS2_GET_FLAG0_PARMOK) // Parameter o.k. ?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PARMERR); // Status: keine guten Parameter
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);  // Befehl abweisen !
                mHS2_CLR_DOUT_NOERROR;                 // Fehler !
                return;
            }

            if (!mHS2_GET_DIN_OT) // Nur in OT starten
            {
                mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in OT
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
                return;
            }

            mHS2_CLR_DOUT0_VALVES;
            mHS2_SET_HS2_FLAG_ACK_BUSY;                // Busy Flag setzen
            mHS2_SET_STATUS0(MC_CYCLE_PUNCH);          // Neuer Status
            mHS2_CLR_DOUT_READY;                       // Zyklus aktiv
            mHS2_CLR_DOUT_F_UP;                        // Spule Fast Up stromlos
            mHS2_SET_DOUT_F_DOWN;                      // Spule Fast Down bestromen
            mHS2_SET_BOOSTREQ_0;                       // und Schnellerregen
            uwTimer2 = 10;                             // Zeitverzögerung für Vorerregung 10 ms
            mTIMER_SET_TMR2RUN;                        // Timer starten
            uwTimer3 = 5000;                           // Timeoutcounter vorbelegen 5000 ms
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

            if (!mHS2_GET_DIN_OT) // OT verlassen ?
            {
                mHS2_SET_DOUT_F_UP;                 // Spule Fast Up vorerregen
                mMC_SET_STATE(MC_STATE_PUNCH_DOWN); // Ja => weiter
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_DOWN:

            if (mHS2_GET_DIN_UT) // UT erreicht ?
            {
                mHS2_SET_DOUT_UT;                 // Signal setzen
                mHS2_CLR_DOUT_F_DOWN;             // Spule Fast Down stromlos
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

            if (!mHS2_GET_DIN_UT) // UT verlassen ?
            {
                mMC_SET_STATE(MC_STATE_PUNCH_UP); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_UP:

            if (mHS2_GET_DIN_OT) // OT erreicht ?
            {
                mHS2_CLR_DOUT_F_UP;                        // Spule Fast Up stromlos
                ubBoostTimeOld = objDir.ubParm_PARM_BOOST; // Alte Boostzeit sichern
                mHS2_SET_BOOST_TIME_3_5;                   // Boostzeit 3.5 sek.
                mHS2_SET_BOOSTREQ_0;                       // L Down Schnellerregen  zum Stop
                mHS2_CLR_HS2_FLAG_PUNCHREQ;                // Request Flag löschen
                mHS2_SET_DOUT_READY;                       // Ready ausgeben
                mMC_SET_STATE(MC_STATE_PUNCH_READY);       // Nächster Zustand
                mHS2_CLR_DOUT_UT;                          // Signal rücksetzen
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_PUNCH_TIMEOUT);        // Ja => Timeout Behandlung
            }
            break;

        case MC_CYCLE_PUNCH_READY:

            if (mHS2_GET_DIN_OT) // OT erreicht ?
            {
                mMC_SET_STATE(MC_STATE_PUNCH_OT); // Fertig
            }
            if (ubSignal == MC_SIGNAL_PUNCH) // Sofortiger Neustart?
            {
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
                mMC_SET_STATE(MC_STATE_PUNCH);             // Gleich wieder starten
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
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
                mMC_SET_STATE(MC_STATE_PUNCH);             // Gleich wieder starten
            }
            else
            {
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
                mHS2_SET_STATUS1(HS2_STATUS1_PUNCH_OK);    // Status
                mHS2_CLR_HS2_FLAG_ACK_BUSY;                // Nicht mehr Busy
                mHS2_SET_STATUS0(MC_CYCLE_BASIC);          // Neuer Status
                mTIMER_CLR_TMR3RUN;                        // TIMER wieder freigeben
                mMC_SET_STATE(MC_STATE_BASIC_READY);
            }
            break;

        case MC_CYCLE_PUNCH_TIMEOUT:

            // STATUS1 wurde bereits gesetzt, je nach Ursache !
            objDir.ubParm_PARM_BOOST = ubBoostTimeOld; // Alte Boostzeit Zurück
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

#endif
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

#ifdef F877

#ORG 0x1000

#endif

void McycleFormStateMachine(uint8_t ubSignal)
{
    static uint8_t ubBoostTimeOld = 0;

#ifdef POTI

    if (mHS2_GET_HS2_FLAG_ECO_POTI)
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
            mHS2_CLR_DOUT0_VALVES;                   // Alle Ventile aus
            mHS2_CLR_DOUT_READY;                     // Zyklus aktiv
            mHS2_SET_DOUT_F_DOWN;                    // Spule schnell nach unten
            mMC_SET_STATE(MC_STATE_FORM_DOWN);       // nächster Zustand
            uwTimer3 = 2000;                         // Timeout-Timer aufziehen
            mTIMER_SET_TMR3RUN;                      // Timer starten

            if (ubSignal == MC_SIGNAL_FORM_END) // Signal = Ende ?
            {
                mMC_SET_STATE(MC_STATE_FORM_UP0); // Nach OT fahren
            }

            break;

        case MC_CYCLE_FORM_DOWN:

            if (objDir.uwParm_RAMPOS >
                objDir.uwParm_POS_OT + (uint16_t)objDir.ubParm_PARM_UT1) // OT verlassen
            {
                mMC_SET_STATE(MC_STATE_FORM_UT); // In UT warten
            }

            if (!mTIMER_GET_TMR3RUN) // OT nicht verlassen - Timeout !
            {
                mHS2_SET_STATUS1(100);                // Status = Prägen HS2_STATUS1_FORM_TMOUT_UT
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT); // nächster Zustand
            }

            if (ubSignal == MC_SIGNAL_FORM_END) // Signal = Ende ?
            {
                mMC_SET_STATE(MC_STATE_FORM_UP0); // Nach OT fahren
            }

            break;

        case MC_CYCLE_FORM_UT:

            if (ubSignal == MC_SIGNAL_FORM_END) // Signal = Ende ?
            {
                mMC_SET_STATE(MC_STATE_FORM_UP0); // Nach OT fahren
            }

            break;

        case MC_CYCLE_FORM_UP0: // Ventile schalten für: fahre nach OT

            mHS2_CLR_DOUT_F_DOWN; // Ja, Spule L1 stromlos
            mHS2_SET_DOUT_F_UP;
            uwTimer3 = 2000;                 // Timeout-Timer aufziehen
            mTIMER_SET_TMR3RUN;              // Timer starten
            mMC_SET_STATE(MC_STATE_FORM_UP); // Nächster Zustand

            break;

        case MC_CYCLE_FORM_UP:

            if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6) // Ready Fenster erreicht ?
            {
                mHS2_SET_DOUT_READY;                // Ready ausgeben
                mHS2_CLR_DOUT_UT;                   // Signal rücksetzen
                mHS2_CLR_HS2_FLAG_FORMREQ;          // Request Flag löschen
                mHS2_SET_STATUS0(MC_CYCLE_FORM);    // Status = Ready
                mMC_SET_STATE(MC_STATE_FORM_READY); // Nächster Zustand
            }

            if (objDir.uwParm_RAMPOS <
                objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT1) // OT Fenster erreicht ?
            {
                mHS2_CLR_DOUT_F_UP;                        // Spule schnell Up abschalten
                ubBoostTimeOld = objDir.ubParm_PARM_BOOST; // Alte Boostzeit sichern
                mHS2_SET_BOOST_TIME_3_5;                   // Boostzeit 3.5 sek.
                mHS2_SET_BOOSTREQ_0;                       // L Down Schnellerregen  zum
                mMC_SET_STATE(MC_STATE_FORM_UP_1);         // Nächster Zustand
            }

            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
            }
            break;

        case MC_CYCLE_FORM_UP_1: // Auf Ready warten

            if (objDir.uwParm_RAMPOS < objDir.uwParm_POS6) // Ready Fenster erreicht ?
            {
                mHS2_SET_DOUT_READY;             // Ready ausgeben
                mHS2_CLR_DOUT_UT;                // Signal rücksetzen
                mHS2_CLR_HS2_FLAG_FORMREQ;       // Request Flag löschen
                mHS2_SET_STATUS0(MC_CYCLE_FORM); // Status = Ready
                mMC_SET_STATE(MC_STATE_FORM_OT); // Nächster Zustand
            }

            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
            }

            break;

        case MC_CYCLE_FORM_READY:

            objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
            if (objDir.uwParm_RAMPOS <
                objDir.uwParm_POS_OT + objDir.ubParm_PARM_OT1) // OT erreicht ?
            {
                mHS2_CLR_DOUT_F_UP;                        // Spule schnell Up abschalten
                ubBoostTimeOld = objDir.ubParm_PARM_BOOST; // Alte Boostzeit sichern
                mHS2_SET_BOOST_TIME_3_5;                   // Boostzeit 3.5 sek.
                mHS2_SET_BOOSTREQ_0;                       // L Down Schnellerregen  zum Stop
                uwTimer2 = 15;                             // TIMER vorbelegen 15ms
                mTIMER_SET_TMR2RUN;                        // TIMER starten
                mMC_SET_STATE(MC_STATE_FORM_OT);           // Nächster Zustand
            }

            if (ubSignal == MC_SIGNAL_FORM) // Neustart?
            {
                mMC_SET_STATE(MC_STATE_FORM); // Gleich wieder starten
            }

            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Fehler
            }
            break;

        case MC_CYCLE_FORM_OT:

            objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
            if (ubSignal == MC_SIGNAL_FORM) // Neustart?
            {
                mMC_SET_STATE(MC_STATE_FORM); // Gleich wieder starten
            }
            else
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_OK); // Neuer Status 1
                mHS2_SET_STATUS0(MC_CYCLE_BASIC);      // Neuer Status 0
                mHS2_CLR_HS2_FLAG_ACK_BUSY;            // Nein, Zyklus nicht mehr aktiv
                mTIMER_CLR_TMR3RUN;                    // TIMER wieder freigeben
                mMC_SET_STATE(MC_STATE_BASIC_READY);   // Zurück
            }
            break;

        case MC_CYCLE_FORM_TIMEOUT: // Timeout Behandlung

            // STATUS1 wurde bereits je nach Ursache gesetzt
            mHS2_CLR_HS2_FLAG_ACK_BUSY;
            objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);     // Neuer Status
            mMC_SET_STATE(MC_STATE_BASIC_LOCKED); // Zurück
            mHS2_CLR_DOUT_NOERROR;                // Fehler !
            mHS2_CLR_FLAG0_HOMEOK;                // Schief gegangen
            mHS2_CLR_DOUT0_VALVES;                // Ventile aus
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
#endif

#ifdef BERO
    if (mHS2_GET_HS2_FLAG_ECO_BERO)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_FORM_START0:

            mHS2_CLR_HS2_FLAG_FORMREQ; // Request Flag löschen

            if (!mHS2_GET_DIN_OT) // Nur in OT starten
            {
                mHS2_SET_STATUS1(HS2_STATUS1_STARTERR); // Status: START nicht in POS2
                mMC_SET_STATE(MC_STATE_BASIC_LOCKED);   // Befehl abweisen !
                return;
            }

            mHS2_SET_STATUS1(HS2_STATUS1_FORM_BUSY); // Status
            mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
            mHS2_SET_STATUS0(MC_CYCLE_FORM);         // Status = Prägen
            mHS2_CLR_DOUT0_VALVES;                   // Alle Ventuile aus
            mHS2_CLR_DOUT_READY;                     // Zyklus aktiv
            mHS2_SET_DOUT_F_DOWN;                    // Spule schnell nach unten
            uwTimer3 = 2000;                         // Timeout-Timer mit 2000ms vorbelegen
            mTIMER_SET_TMR3RUN;                      // Timeout-Timer starten
            mMC_SET_STATE(MC_STATE_FORM_DOWN);       // nächster Zustand
            break;

        case MC_CYCLE_FORM_DOWN:

            if (!mHS2_GET_DIN_OT) // OT verlassen ?
            {
                mMC_SET_STATE(MC_STATE_FORM_UT); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
            }
            break;

        case MC_CYCLE_FORM_UT:

            if (ubSignal == MC_SIGNAL_FORM_END) // Umsteuern ?
            {
                mMC_SET_STATE(MC_STATE_FORM_UP0); // Nächster Zustand
            }
            break;

        case MC_CYCLE_FORM_UP0:

            mHS2_CLR_DOUT_F_DOWN;            // Ja, Spule Schnell Down aus
            mHS2_SET_DOUT_F_UP;              // Spule Schnell UP ein
            uwTimer3 = 2000;                 // Timeout-Timer aufziehen
            mTIMER_SET_TMR3RUN;              // Timer starten
            mMC_SET_STATE(MC_STATE_FORM_UP); // Nächster Zustand

            break;

        case MC_CYCLE_FORM_UP:

            if (mHS2_GET_DIN_OT) // OT erreicht ?
            {
                mHS2_CLR_DOUT_UT;                          // Signal rücksetzen
                mHS2_SET_DOUT_READY;                       // Ready ausgeben
                ubBoostTimeOld = objDir.ubParm_PARM_BOOST; // Alte Boostzeit sichern
                mHS2_SET_BOOST_TIME_3_5;                   // Boostzeit 3.5 sek.
                mHS2_CLR_DOUT_F_UP;                        // Spule schnell Up abschalten
                mHS2_SET_BOOSTREQ_0;                       // L Down Schnellerregen  zum Stop
                mHS2_CLR_HS2_FLAG_FORMREQ;                 // Request Flag löschen
                mHS2_SET_STATUS0(MC_CYCLE_FORM);           // Status = Ready
                mMC_SET_STATE(MC_STATE_FORM_READY);        // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_FORM_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_FORM_TIMEOUT);        // Nächster Zustand
            }
            break;

        case MC_CYCLE_FORM_READY:

            if (mHS2_GET_DIN_OT) // OT erreicht ? OT2 !! P0047-01/Bra
            {
                uwTimer2 = 15;                   // TIMER vorbelegen 15ms
                mTIMER_SET_TMR2RUN;              // TIMER starten
                mMC_SET_STATE(MC_STATE_FORM_OT); // Fertig
            }
            if (ubSignal == MC_SIGNAL_FORM) // Sofortiger Neustart?
            {
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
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
                objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
                mMC_SET_STATE(MC_STATE_FORM); // Gleich wieder starten
            }
            else
            {
                if (!mTIMER_GET_TMR2RUN)
                {
                    objDir.ubParm_PARM_BOOST = ubBoostTimeOld;
                    mHS2_SET_STATUS1(HS2_STATUS1_FORM_OK); // Status
                    mHS2_CLR_HS2_FLAG_ACK_BUSY;            // Nein, Zyklus nicht mehr aktiv
                    mTIMER_CLR_TMR3RUN;                    // TIMER wieder freigeben
                    mMC_SET_STATE(MC_STATE_BASIC_READY);   // Zurück
                }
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
#endif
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

#ifdef F877

#SEPARATE

#endif

void McycleHomeStateMachine(uint8_t ubSignal)
{
#ifdef poti
    if (mHS2_GET_HS2_FLAG_ECO_POTI)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_HOME_START:

            mHS2_SET_STATUS1(HS2_STATUS1_HOME_BUSY); // Status
            mHS2_CLR_FLAG0_HOMEOK;                   // Neuer Versuch
            mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
            mHS2_SET_STATUS0(MC_CYCLE_HOME);         // Neuer Status
            mHS2_CLR_DOUT_READY;                     // Kein Ready
            mHS2_CLR_DOUT0_VALVES;                   // Alle Ventile aus
            mMC_SET_STATE(MC_STATE_HOME_F_UP);       // Nächster Zustand
            objDir.uwParm_POS_OT = 0;
            break;

        case MC_CYCLE_HOME_F_UP:

            mHS2_SET_DOUT_F_UP; // Spule Fast Up bestromen
            uwTimer3 = 5000;    // TIMEOUT COUNTER vorbelegen 5000 ms dezimal P0047-02/Bra
            mTIMER_SET_TMR3RUN; // TIMEOUT COUNTER starten
            mMC_SET_STATE(MC_STATE_HOME_SEEK_1); // Nächster Zustand
            break;

        case MC_CYCLE_HOME_SEEK_1:

            if (objDir.uwParm_RAMPOS < HS2_REFPOS1) // Stössel oberhalb Parameter 1?
            {
                mHS2_CLR_DOUT_F_UP;   // Spule Fast Up stromlos
                mHS2_SET_DOUT_F_DOWN; // Spule Fast Down bestromen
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
                mHS2_CLR_DOUT_F_DOWN;               // Spule Slow Down stromlos
                mHS2_SET_BOOSTREQ_1;                // F_UP schnellerregen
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
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);       // Status Basic
            mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Zyklus nicht mehr aktiv
            mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED); // Zurück
            mHS2_SET_DOUT_NOERROR;                  // Fehlerbit löschen !
            mHS2_SET_FLAG0_HOMEOK;                  // Erfolg merken
            break;

        case MC_CYCLE_HOME_TIMEOUT:

            // STATUS0 wurde bereits je nach Ursache gesetzt !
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
#endif

#ifdef BERO

    if (mHS2_GET_HS2_FLAG_ECO_BERO)
    {
        switch (ubMcState)
        {
        case MC_CYCLE_HOME_START:

            mHS2_SET_STATUS1(HS2_STATUS1_HOME_BUSY); // Status
            mHS2_CLR_FLAG0_HOMEOK;                   // Neuer Versuch
            mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
            mHS2_SET_STATUS0(MC_CYCLE_HOME);         // Neuer Status
            mHS2_CLR_DOUT_READY;                     // Kein Ready
            mHS2_CLR_DOUT0_VALVES;                   // Alle Ventile aus
            mMC_SET_STATE(MC_STATE_HOME_F_UP);       // Nächster Zustand
            uwTimer3 = 5000;    // TIMEOUT COUNTER vorbelegen 5000 ms dezimal P0047-02/Bra
            mTIMER_SET_TMR3RUN; // TIMEOUT COUNTER starten
            break;

        case MC_CYCLE_HOME_F_UP:

            mHS2_SET_DOUT_F_UP;                     // Spule Fast Up bestromen
            mMC_SET_STATE(MC_STATE_HOME_F_UP_WAIT); // Nächster Zustand
            break;

        case MC_CYCLE_HOME_F_UP_WAIT:

            if (mHS2_GET_DIN_OT) // OT?
            {
                mHS2_CLR_DOUT_F_UP;                  // Spule Fast Up stromlos
                mHS2_SET_BOOSTREQ_0;                 // L Down schnellerregen
                mMC_SET_STATE(MC_STATE_HOME_SEEK_1); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN)
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);        // Ja !
            }
            break;

        case MC_CYCLE_HOME_SEEK_1:

            if (!mHS2_GET_DIN_OT) // Stössel unterhalb OT
            {
                mHS2_SET_BOOSTREQ_1;                 // L Up schnellerregen
                uwTimer2 = 50;                       // Timer vorbelegen 50 ms
                mTIMER_SET_TMR2RUN;                  // Timer starten
                mMC_SET_STATE(MC_STATE_HOME_SEEK_2); // Nächster Zustand
            }
            else
            {
                mMC_SET_STATE(MC_STATE_HOME_READY); // Nächster Zustand
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);        // Ja !
            }
            break;

        case MC_CYCLE_HOME_SEEK_2:

            if (!mTIMER_GET_TMR2RUN) // Zeit abgelaufen
            {
                if (mHS2_GET_DIN_OT)
                {
                    mMC_SET_STATE(MC_STATE_HOME_READY); // Nächster Zustand
                }
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_HOME_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_HOME_TIMEOUT);        // Ja !
            }
            break;

        case MC_CYCLE_HOME_READY:

            mHS2_SET_STATUS1(HS2_STATUS1_HOME_OK);  // Status
            mHS2_CLR_HS2_FLAG_ACK_BUSY;             // Zyklus nicht mehr aktiv
            mMC_SET_STATE(MC_STATE_BASIC_UNLOCKED); // Zurück
            mHS2_SET_STATUS0(MC_CYCLE_BASIC);       // Status Basic
            mHS2_SET_DOUT_NOERROR;                  // Fehlerbit löschen !
            mHS2_SET_FLAG0_HOMEOK;                  // Erfolg merken
            break;

        case MC_CYCLE_HOME_TIMEOUT:

            // STATUS0 wurde bereits je nach Ursache gesetzt !
            mHS2_CLR_DOUT_F_UP;                   // Spule Fast Up stromlos
            mHS2_CLR_DOUT_F_DOWN;                 // Spule Fast DN stromlos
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
#endif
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

#ifdef F877

#SEPARATE

#endif

void McycleSeekStateMachine(uint8_t ubSignal)
{
    static uint8_t ubCounter = 0;
    uint8_t        ubTmp;

    ubTmp = 0;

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
        mHS2_CLR_HS2_FLAG_SEEKPOS1REQ; // P0047-55
        mMC_SET_STATE(MC_STATE_SEEK);
        break;

    case MC_SIGNAL_SEEK_UD_POS2: // Position 2 ?

        objDir.uwParm_POS_OT = objDir.uwParm_POS2;
        mHS2_CLR_HS2_FLAG_SEEKPOS2REQ; // P0047-55
        mMC_SET_STATE(MC_STATE_SEEK);
        break;

    default:

        break;
    }

    switch (ubMcState)
    {
    case MC_CYCLE_SEEK_START:

        ubCounter++;
        mHS2_CLR_DOUT0_VALVES;                   // Alle Ventile aus
        mHS2_SET_STATUS1(HS2_STATUS1_SEEK_BUSY); // Status
        mHS2_SET_HS2_FLAG_ACK_BUSY;              // Zyklus aktiv
        mHS2_SET_STATUS0(MC_CYCLE_SEEK);         // Status seek
        uwTimer3 = 5000;    // TIMEOUT COUNTER vorbelegen 5000ms P0047-01/Bra Dezimal !
        mTIMER_SET_TMR3RUN; // TIMEOUT COUNTER starten
        uwTimer2 = 15;      // TIMER vorbelegen 15 ms
        mTIMER_SET_TMR2RUN; // TIMER starten

        if (objDir.uwParm_RAMPOS < objDir.uwParm_POS_OT) // Stössel oberhalb?
        {
            mHS2_SET_DOUT_F_DOWN;              // Spule Slow Down bestromen
            mHS2_CLR_DOUT_F_UP;                // Andere Spule AUS P0047-01/Bra
            mMC_SET_STATE(MC_STATE_SEEK_DOWN); // Nächster Zustand: auf Position warten
            break;
        }
        else if (objDir.uwParm_RAMPOS > objDir.uwParm_POS_OT) // Stössel unterhalb?
        {
            mHS2_SET_DOUT_F_UP;              // Spule Slow Up bestromen
            mHS2_CLR_DOUT_F_DOWN;            // Andere Spule AUS P0047-01/Bra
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

        if (!mTIMER_GET_TMR2RUN) // hat F_DN sicher angezogen ?
        {
            mHS2_SET_DOUT_F_UP; // Spule Slow Up vor-bestromen
        }

        if (1) // ! mTIMER_GET_TMR2RUN )
        {
            ubTmp = objDir.ubParm_PARM_UT2 - (objDir.ubParm_PARM_UT2 >> 2);
            if (objDir.uwParm_RAMPOS >
                (objDir.uwParm_POS_OT - (uint16_t)ubTmp)) // Stössel unterhalb oberer
            {                                             // Grenze?
                mHS2_CLR_DOUT_F_DOWN;                     // Spule Slow Down Stromlos
                mHS2_CLR_DOUT_F_UP;                       // Spule Slow Up war bereits voreeregt
                mHS2_SET_BOOSTREQ_1;                      // Boost Puls auf Fast-UP
                uwTimer2 = 4;                             // TIMER vorbelegen 4 ms
                mTIMER_SET_TMR2RUN;                       // TIMER starten
                mMC_SET_STATE(MC_STATE_SEEK_END);         // Fertig ! P0047-01/Bra
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_SEEK_TMOUT_UT); // Status
                mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);        // Timeout Behandlung
            }
        }
        break;

    case MC_CYCLE_SEEK_UP:

        if (!mTIMER_GET_TMR2RUN) // hat F_UP sicher angezogen ?
        {
            mHS2_SET_DOUT_F_DOWN; // Spule Slow Up vor-bestromen
        }

        if (1) // ! mTIMER_GET_TMR2RUN )
        {
            ubTmp = objDir.ubParm_PARM_OT2 - (objDir.ubParm_PARM_OT2 >> 2);
            if (objDir.uwParm_RAMPOS <
                (objDir.uwParm_POS_OT + (uint16_t)ubTmp)) // Stössel oberhalb unterer
            {                                             // Grenze?
                mHS2_CLR_DOUT_F_UP;                       // Spule Fast Up Stromlos
                mHS2_CLR_DOUT_F_DOWN;                     // Spule Fast Dn war bereits voreeregt
                mHS2_SET_BOOSTREQ_0;                      // Boost Puls auf Fast-DOWN
                uwTimer2 = 4;                             // TIMER vorbelegen 4 ms
                mTIMER_SET_TMR2RUN;                       // TIMER starten
                mMC_SET_STATE(MC_STATE_SEEK_END);         // Fertig ! P0047-01/Bra
            }
            if (!mTIMER_GET_TMR3RUN) // Timeout?
            {
                mHS2_SET_STATUS1(HS2_STATUS1_SEEK_TMOUT_OT); // Status
                mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT);        // Timeout Behandlung
            }
        }
        break;

    case MC_CYCLE_SEEK_END:

        ubCounter = 0;
        mHS2_SET_STATUS1(HS2_STATUS1_SEEK_OK); // Status
        mHS2_SET_STATUS0(MC_CYCLE_BASIC);      // Status Ready
        mHS2_CLR_DOUT_F_UP;                    // Spule Slow Up Stromlos
        mHS2_CLR_DOUT_F_DOWN;                  // Spule Slow Down Stromlos
        mHS2_CLR_HS2_FLAG_ACK_BUSY;            // Zyklus nicht mehr aktiv
        mMC_SET_STATE(MC_STATE_BASIC_READY);   // Zurück
        mHS2_SET_HS2_FLAG_SEEKFINISH;          // Beendigung signalisieren
        break;

        if (!mTIMER_GET_TMR2RUN)
        {
            if ((objDir.uwParm_RAMPOS >
                 (objDir.uwParm_POS_OT - (uint16_t)objDir.ubParm_PARM_OT2)) &&
                (objDir.uwParm_RAMPOS < (objDir.uwParm_POS_OT + (uint16_t)objDir.ubParm_PARM_UT2)))
            {
                ubCounter = 0;
                mHS2_SET_STATUS1(HS2_STATUS1_SEEK_OK); // Status
                mHS2_SET_STATUS0(MC_CYCLE_BASIC);      // Status Ready
                mHS2_CLR_DOUT_F_UP;                    // Spule Slow Up Stromlos
                mHS2_CLR_DOUT_F_DOWN;                  // Spule Slow Down Stromlos
                mHS2_SET_DOUT_READY;                   // Ready ausgeben
                mHS2_CLR_HS2_FLAG_ACK_BUSY;            // Zyklus nicht mehr aktiv
                mMC_SET_STATE(MC_STATE_BASIC_READY);   // Zurück
                mHS2_SET_HS2_FLAG_SEEKFINISH;          // Beendigung signalisieren
            }
            else
            {
                if (ubCounter > 5)
                {
                    mHS2_SET_STATUS1(HS2_STATUS1_SEEK_ERR);
                    mMC_SET_STATE(MC_STATE_SEEK_TIMEOUT); // Timeout Behandlung
                }
                mMC_SET_STATE(MC_STATE_SEEK); // Zurück zum Start
            }
        }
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

#ifdef F877

#SEPARATE

#endif

void McycleJogStateMachine(uint8_t ubSignal)
{
    switch (ubSignal) // Globale Signale
    {
    case MC_SIGNAL_JOG_STOP: // JOG Ende

        mHS2_SET_STATUS0(MC_CYCLE_BASIC); // Status gesperrt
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
            mHS2_CLR_DOUT_F_UP;   // Spule Fast Up aus
            mHS2_SET_DOUT_F_DOWN; // Spule Fast Down bestromen
        }
        else if (!mHS2_GET_DIN_START1 && mHS2_GET_DIN_START2)
        {
            mHS2_CLR_DOUT_F_DOWN; // Spule Fast Down aus
            mHS2_SET_DOUT_F_UP;   // Spule Fast Up bestromen
        }
        else
        {
            mHS2_CLR_DOUT_F_DOWN; // Spule Fast Down aus
            mHS2_CLR_DOUT_F_UP;   // Spule Fast Up aus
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

/****************** Ende: MCYCLE.C ******************************************/

//---------------------------------------------------------------------------
//
// Modul    : P0047-55.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptprogramm
//
// Datum    : 11.02.05/Hai
//            Version für PIC16F877/A
//
//			  READY wenn RAMPOS > POS6
//			  UDSEL Anforderung merken
//			  Resettelegramm Quittieren
//			  Warmstart nach Softreset
//			  Punch/Form auch aus Pos1
//
//			  Nach UDSEL Betätigung geht SeekPos nicht mehr -> behoben
//			  Nach UDSEL Betätigung vibriert Stößel -> behoben
//
//---------------------------------------------------------------------------

#define F877
#define full

#ifdef F877

// #include "16F877.h"

#else

#include "16F874.h"

#endif

// #DEVICE ICD=TRUE
//
// #include "version.h"
// #include "asy232.h"
// #include "timer.h"
// #include "mcycle.h"
// #include "hs2.h"
// #include "selftest.h"
//
// #ORG 0x0EDF, 0x0FFF {}
//
// #include "timer.c"
// #include "hs2.c"
// #include "mcycle.c"
// #include "init.c"
// #include "asy232.c"
// #include "selftest.c"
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

//-------------------- Ende: P0047-55.C ------------------------------------------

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

//---------------------------- Ende: TIMER.C -----------------------------------------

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
void timer0_isr()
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

static uint8_t ubSignal;

void Init_P0047_55()
{
    Hs2DInInit();
    Hs2DOutInit();
    SwitchXBit_init();
    //    UartInit();
    Rs232_Init();
    //    Adc_init();
    adc_init();

    ubSignal = 0;

    //	WarmStart:
    HwInitPic16f877();                 // Initialisierung Pic
    HS2InitVariables();                // Vorbelegen
    Asy232init(ASY_BAUD_9600_8_20MHZ); // Schnittstelleninitialisierung
    Hs2ReadDINs();                     // Dip-Switch lesen

    // TODO: What was this for?
    // #ifdef F877

    //     if (objDir.ubParm_MODE == 0x0F) // Selbsttest ?
    //                                     //	        Selftest();          // Aufruf Selbsttest
    //                                     Funktion

    // #endif

    HS2InitParameters();  // Für Parameter muß MODE schon eingelesen sein
    Hs2MessageHandler(1); // Messagehandler Initialisieren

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
                             //	            DELAY_MS(250);
            HAL_Delay(250);
        }
    }

    mHS2_SET_DOUT_NOERROR; // Bis jetzt kein Fehler ...
}

void Loop_P0047_55()
{
    if (!mHS2_GET_DIN_RUN) // RUN von PLC ?
    {
        // TODO: Reset
        // goto WarmStart;
    }

    ubDIN0_OLD = objDir.ubParm_DIN0; // Vorgeschichte für Flankenerkennung
    Hs2ReadDINs();                   // Digitale Eingänge lesen
    Hs2ReadAIN0();                   // Analogwert lesen

    ubSignal = Hs2GetSignal();    // HW Signal (braucht Flankenerkennung)
    McycleStateMachine(ubSignal); // Nachricht verarbeiten

    // Hs2WriteDOUTs();                         // Digitale Ausgänge schreiben

    ubSignal = Hs2MessageHandler(0); // Telegramm verarbeiten
    if (ubSignal == MC_SIGNAL_RESET)
    {
        // TODO: Reset
        // goto WarmStart;
    }

    McycleStateMachine(ubSignal); // Nachricht verarbeiten

    Hs2WriteDOUTs();            // Digitale Ausgänge schreiben
    Hs2GenerateBoosterSignal(); // Bearbeitung Boostausgänge
}

void Task_P0047_55()
{
    timer0_isr();
}
