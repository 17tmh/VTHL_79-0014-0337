

//--------------------------------------------------------------------------------
// Modul    : HS2FANUC.C
// Autor    : Bert Brahmer, H+L hydraulic, D71277 Rutesheim
// Inhalt   : Hauptmodul für HS2
//

// Datum    : 26.10.03/Bra P0047-70 Fanuc PUNCH READER
//            Hs2MessageHandler() aus HS2.C extrahiert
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

// #ORG 0x1C00

//----------------------------------------------------------------------
//
//  Funktion    : int8 Hs2MessageHandler( void )
//  Parameter   : Zustand, 0 für normale Abarbeitung
//  Return      : Signal
//
//  Bearbeitung eingehender Kommandos
//
//----------------------------------------------------------------------
int8 HS2MessageHandler(int8 ubSignal)
{
    switch (ubSignal)
    {
    case HS2_MSG_SIGNAL_INIT: // Clear and (re)start

        ubHS2MsgHandlerState = HS2_MSG_INIT;
        break;

    case HS2_MSG_SIGNAL_NOP: // Normal operation

        break;

    default: // Unknown: init

        ubHS2MsgHandlerState = HS2_MSG_INIT;
        break;
    }

    ubSignal = MC_SIGNAL_NOP; // Vorbelegen

    // P0047-72
    // Neues Telegramm jederzeit mit REQ aufsetzen
    //
    if ((mHS2_GET_DIN_REQ && !mHS2_GET_DIN_REQ_OLD) // Fanuc PLC meldet neue Daten
        || (ubParm_MODE & 0x8)                      // Bit 3 = Test Mode ohne HW Handshake
    )
        goto HS2_MSG_WAIT_REQ_ACTION; // Yeah ! Goto !

    switch (ubHS2MsgHandlerState) // Zustandsautomat für Message-Puffer
    {
    case HS2_MSG_INIT: // Empfang aktivieren P0047-70: Fanuc

        if (!(ubParm_MODE & 0x8)) // Nicht für Test Mode
            mHS2_CLR_DOUT_ACK;    // PLC: HS2 wartet auf REQ

        ubHS2MsgHandlerState = HS2_MSG_WAIT_REQ; // Auf REQ warten
        break;

    case HS2_MSG_WAIT_REQ: // Warte auf REQ

        if ((mHS2_GET_DIN_REQ && !mHS2_GET_DIN_REQ_OLD) // Fanuc PLC meldet neue Daten
            || (ubParm_MODE & 0x8)                      // Bit 3 = Test Mode ohne HW Handshake
        )
        {
        HS2_MSG_WAIT_REQ_ACTION:
            mASY232_CLR_COM_CTRL;                     // RS232 Flags und Pointer löschen
            mASY232_SET_RX_FLAG;                      // jetzt empfangen
            uwRS232Checksum = 0;                      // Neues Spiel, neues Glück
            Asy232init(ASY_BAUD_9600_8_20MHZ);        // UART Init = ausputzen
            if (!(ubParm_MODE & 0x8))                 // Real Mode: ACK stehen lassen
                mHS2_CLR_DOUT_ACK;                    // PLC: HS2 meldet Bereitschaft für RX
            ubHS2MsgHandlerState = HS2_MSG_WAIT_DATA; // Auf Telegramm warten
        }
        break;

    case HS2_MSG_WAIT_DATA: // Auf RX Daten Telegramm (5 Bytes) warten

        if (mASY232_GET_ERR_COM_FLAG)
            ubHS2MsgHandlerState = HS2_MSG_INIT;

        if (!mASY232_GET_RX_FLAG && !mASY232_GET_ERR_COM_FLAG) // Daten sind da
        {                                                      // RX Telegramm (16 Bit) auswerten
            // 16 Bit aus RX Buffer zusammenbauen
            uwRS232Data = (int16)ubComBuffer[2];
            uwRS232Data <<= 8;
            uwRS232Data |= (int16)ubComBuffer[3];
            mASY232_CLR_COM_CTRL;
            mASY232_SET_RX_FLAG;
            ubHS2MsgHandlerState = HS2_MSG_WAIT_CHK; // jetzt auf CHKSUM warten
        }
        break;

    case HS2_MSG_WAIT_CHK: // Auf RX CHECKSUM Telegramm (5 Bytes) warten

        if (mASY232_GET_ERR_COM_FLAG)
            ubHS2MsgHandlerState = HS2_MSG_INIT;

        if (!mASY232_GET_RX_FLAG && !mASY232_GET_ERR_COM_FLAG) // Daten sind da
        {                                                      // RX Telegramm (16 Bit) auswerten
            // 16 Bit aus RX Buffer zusammenbauen
            uwRS232Checksum = (int16)ubComBuffer[2];
            uwRS232Checksum <<= 8;
            uwRS232Checksum |= (int16)ubComBuffer[3];
            if (uwRS232Data == uwRS232Checksum)
            {
                ubHS2MsgHandlerState = HS2_MSG_ACCEPT; // CHK o.k. -> Daten auswerten
            }
            else
            {
                ubHS2MsgHandlerState = HS2_MSG_REJECT; // CHK err  -> Daten NICHT bestätigen
            }
        }
        break;

    case HS2_MSG_ACCEPT: // Gültige RX Daten (16 Bit) in uwRS232Data

        // In einer Serie von Vergleichen "if ( uwRS232Data > HS2_TELE_xxx )" wird
        // der Telegrammtyp ermittelt. Die Vergleiche müssen in absteigender
        // Reihenfolge erfolgen !!!!

        if (uwRS232Data >= HS2_TELE_CMD) // Kommando ?

        {
            uwRS232Data -= HS2_TELE_CMD; // Codierung wegwerfen

            switch ((int8)uwRS232Data) // Kommando asuwerten
            {
            case HS2_CMD_RESET: // RESET

                ubSignal             = MC_SIGNAL_RESET;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
                break;

            case HS2_CMD_HOME: // HOME

                ubSignal             = MC_SIGNAL_HOME;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
                break;

            case HS2_CMD_SEEK1: // SEEK POS 1

                ubSignal             = MC_SIGNAL_SEEK_UD_POS1;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
                break;

            case HS2_CMD_SEEK2: // SEEK POS 2

                ubSignal             = MC_SIGNAL_SEEK_UD_POS2;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
                break;

            case HS2_CMD_PUNCH: // PUNCH

                ubSignal             = MC_SIGNAL_PUNCH;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
                break;

            case HS2_CMD_FORM_ON: // FORM ON

                ubSignal             = MC_SIGNAL_FORM;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
                break;

            case HS2_CMD_FORM_OFF: // FORM OFF

                ubSignal             = MC_SIGNAL_FORM_END;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
                break;

            case HS2_CMD_HOVER_ON: // FORM ON

                ubSignal             = MC_SIGNAL_HOVER;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
                break;

            case HS2_CMD_HOVER_OFF: // FORM OFF

                ubSignal             = MC_SIGNAL_HOVER_END;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
                break;

            case HS2_CMD_JOG_ON: // JOG ON

                ubSignal             = MC_SIGNAL_JOG_START;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
                break;

            case HS2_CMD_JOG_OFF: // JOG OFF

                ubSignal             = MC_SIGNAL_JOG_STOP;
                ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
                break;

            default: // Ungültig

                ubHS2MsgHandlerState = HS2_MSG_REJECT; // Nicht bestätigen
                break;
            }
        }

        else if (uwRS232Data >= HS2_TELE_TIME2) // TIME2 ?
        {
            ubParm_TIME2 = (int8)(uwRS232Data - HS2_TELE_TIME2); // Umrechnen
            if (HS2ParameterCheck())
                mHS2_CLR_FLAG0_PARMOK; // Parameter schlecht !
            else
                mHS2_SET_FLAG0_PARMOK;              // Parameter o.k. !
            ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
        }

        else if (uwRS232Data >= HS2_TELE_POS6) // POS6 ?
        {
            uwParm_POS6 = uwRS232Data - HS2_TELE_POS6; // Umrechnen
            if (HS2ParameterCheck())
                mHS2_CLR_FLAG0_PARMOK; // Parameter schlecht !
            else
                mHS2_SET_FLAG0_PARMOK;              // Parameter o.k. !
            ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
        }

        else if (uwRS232Data >= HS2_TELE_POS5) // POS5 ?
        {
            uwParm_POS5 = uwRS232Data - HS2_TELE_POS5; // Umrechnen
            if (HS2ParameterCheck())
                mHS2_CLR_FLAG0_PARMOK; // Parameter schlecht !
            else
                mHS2_SET_FLAG0_PARMOK;              // Parameter o.k. !
            ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
        }

        else if (uwRS232Data >= HS2_TELE_POS2) // POS2 ?
        {
            uwParm_POS2 = uwRS232Data - HS2_TELE_POS2; // Umrechnen
            if (HS2ParameterCheck())
                mHS2_CLR_FLAG0_PARMOK; // Parameter schlecht !
            else
                mHS2_SET_FLAG0_PARMOK;              // Parameter o.k. !
            ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
        }

        else if (uwRS232Data >= HS2_TELE_POS1) // POS1 ?
        {
            uwParm_POS1 = uwRS232Data - HS2_TELE_POS1; // Umrechnen
            if (HS2ParameterCheck())
                mHS2_CLR_FLAG0_PARMOK; // Parameter schlecht !
            else
                mHS2_SET_FLAG0_PARMOK;              // Parameter o.k. !
            ubHS2MsgHandlerState = HS2_MSG_CONFIRM; // Bestätigen
        }

        else // Ungültige Daten ?
        {
            ubHS2MsgHandlerState = HS2_MSG_REJECT; // Nicht bestätigen
        }

        break; // Ende der Daten-Interpretation

    case HS2_MSG_CONFIRM: // Gültige RX Daten (16 Bit) bestätigen

        mHS2_SET_DOUT_ACK;                       // PLC: ACK = HS2 hat Daten akzeptiert
        ubHS2MsgHandlerState = HS2_MSG_WAIT_REQ; // .. und auf nächsten REQ warten
        ubMsgCounter++;
        break;

    case HS2_MSG_REJECT: // Ungültige RX Daten, oder CHKSUM, oder Timeout

        mHS2_CLR_DOUT_ACK;                   // PLC: ACK = HS2 hat Daten NICHT akzeptiert
        ubHS2MsgHandlerState = HS2_MSG_INIT; // .. und auf nächsten REQ warten
        break;

    } //------------- Ende der State-Machine ---------------------------

    if (ubSignal == MC_SIGNAL_RESET)
    {
        mHS2_SET_DOUT_ACK; // PLC: ACK = HS2 hat Daten akzeptiert
        Hs2WriteDOUTs();   // Sofort raus
        uwTimer2 = 20;     // 20 ms warten
        mTIMER_SET_TMR2RUN;
        while (mTIMER_GET_TMR2RUN)
            ;
    }

    return (ubSignal); // Neues Signal oder NOP
}

//------------------------------ Ende:HS2FANUC.C -------------------------------------
