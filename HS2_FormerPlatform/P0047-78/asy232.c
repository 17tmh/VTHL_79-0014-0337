//----------------------------------------------------------------------
//
// Modul    : Asy232.C
// Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Routienen für serielle schnittstelle
//
// Datum    : 27.06.02/Hai (in Arbeit)
//            Version für PIC16F874
//
// Datum    : 31.02.02/Bra
//            Vernünftige Kommetare
//
// Datum    : 26.10.03/Bra          P0047-70f
//            RX-Telegramme 5 Byte ( Fanuc PUNCH READER Format)
//
//----------------------------------------------------------------------

//----------------------------------------------------------------------
//
//  Funktion    : int8 Asy232Init( int8 ubBaudrate )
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
int8 Asy232init(int8 ubBaudrate)
{
    int8 ubDummy;
    int8 ubRet;

    trisc6 = 0;    // PORT C6 = TXD
    trisc7 = 1;    // PORT C7 = RXD
    TXSTA  = 0x22; // 8 Bit, TXen, Async, Low Baud, TXempty
    RCSTA  = 0x90; // Receive 8 Bit

    ubRet = 0;

    switch (ubBaudrate)
    {
    case 0:
        SPBRG = 0xFF; // Baudrate = 1200
        break;
    case 1:
        SPBRG = 0x20; // Baudrate = 9600
        break;
    case 2:
        SPBRG = 0x0F; // Baudrate = 19200
        break;
    case 3:
        SPBRG = 0x07; // Baudrate = 38400
        break;
    default:
        ubRet = 1; // Parameter-Fehler !!!
        break;
    }

    mASY232_CLR_REC_INT_FLAG(ubDummy);

    RCREG = 0; /*Empfangsregister löschen*/

#ifdef NEVER
Ursprünglich:
    if (ubRet == 0)
        mASY232_AKTIVATE_RX;

Aber:
#define mASY232_AKTIVATE_RX spen = 1;
    oerr                         = 0;
    ferr                         = 0;
    cren                         = 1;
    txen                         = 0;
    rcie                         = 0;
    rcif = 0 das ergibt dann UNGEWOLLT und FEHLERHAFT : if (ubRet == 0) spen = 1;
    oerr                                                                     = 0;
    ... rcif                                                                 = 0;
    Richtige  Lösung
        : mit Klammerung !!!Das Macro mASY232_AKTIVATE_RX ist nicht nebenwirkungsfrei definiert !!!
#endif
          if (ubRet == 0)
    {
        mASY232_AKTIVATE_RX;
    }
    return (ubRet);
}

//*********************************************************************
//
//  Funktion    : int8 Asy232comHandler( void )
//  Parameter   : -
//  Return      : -
//                 1 - Error
//
// Wird zeitgesteuert im Interrupt mit 5 kHz aufgerufen.
//
// Empfangs- bzw. Sende-Puffer bearbeiten.
//
//*********************************************************************
int8 Asy232ComHandler(void)
{
    int8 ubDummy;

    if (oerr) // Overrun?
    {
        cren = 0;                 // RX anhalten ..
        cren = 1;                 // und freigeben - löscht den OERR !
        mASY232_CLR_INDEX_COM;    // RX-Buf reset
        mASY232_SET_ERR_COM_FLAG; // Fehler signalisieren
    }

    if (rcif && mASY232_GET_RX_FLAG) // RX-Mode und Zeichen im UART
    {
        if ((ubParm_MODE & 0x8)) // Nur für Test Mode
            mHS2_CLR_DOUT_ACK;   // Neues telegramm: ACK löschen

        ubComBuffer[mASY232_GET_INDEX_COM] = RCREG; // Zeichen ablegen

        ubTimer0 = 50; // Timeout für nächstes Zeichen: 10 ms
        mTIMER_SET_TMR0RUN;
        mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM + 1); // Buffer-Pointer weiterschalten

        if (mASY232_GET_INDEX_COM == ASY232_PROT_LENGTH) // Telegramm vollständig ?
        {
            mASY232_CLR_RX_FLAG; // Fertig melden
        }
    }
    else if (rcif)
    {
        mASY232_CLR_REC_INT_FLAG(ubDummy);
    }

    if (mASY232_GET_INDEX_COM < ASY232_PROT_LENGTH // Timeout bei RX ?
        && mASY232_GET_INDEX_COM && !mTIMER_GET_TMR0RUN && mASY232_GET_RX_FLAG)
    {
        mASY232_CLR_INDEX_COM;    // RX-Buffer verwerfen
        mASY232_SET_ERR_COM_FLAG; // Fehler melden
    }

    if (mASY232_GET_TX_FLAG) // Telegramm Senden ?
    {
        if (!txen) // Vor erstem byte aktivieren
        {
            mASY232_AKTIVATE_TX;
        }
        if (trmt && (mASY232_GET_INDEX_COM)) // UART frei ?
        {
            TXREG = ubComBuffer[ASY232_PROT_LENGTH -
                                mASY232_GET_INDEX_COM]; // Zeichen aus TX-Buffer auf UART schreiben
            mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM - 1); // TX-Buf Ptr weiterschalten
        }
        if (trmt && !mASY232_GET_INDEX_COM) // Telegramm vollst. 'raus ?
        {
            mASY232_CLR_TX_FLAG; // Fertig melden
            mASY232_AKTIVATE_RX; // Auf Empfang schalten
            mASY232_SET_RX_FLAG;
        }
    }
}

//--------------------- Ende: ASY232.C -------------------------------------
