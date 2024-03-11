/*********************************************************************
 *
 * Modul    : selftest.C
 * Autor    : Daniel Haiber, H+L hydraulic, D71277 Rutesheim
 * Inhalt   : Routienen für Selbsttest HS2
 *
 * Datum    : 24.10.02/Hai
 *
 *
 *********************************************************************
 */

#define NO_SELFTEST_CODE                                                                           \
    0 // 0 - keine Unterdrückung des Selftest code
      // 1 - Untedrückung (CODE Größe für ICD Debug)

//------------------------------------------------------------------
//
//  Funktion    : void Selftest( void )
//  Parameter   : -
//  Return      : -
//
//  Endlosschleife
//
//------------------------------------------------------------------

#ifdef 16F877

#ORG 0x1800

#endif

void Selftest(void)
{
    while (1)
    {
        if (SelftestBoost01())
            break;
        if (SelftestDout014())
            break;
#if !defined P16F628

        if (SelftestBoost23())
            break;

        if (SelftestDout235())
            break;
#ifdef full
        if (mHS2_GET_HS2_FULL)
        {
            if (SelftestDout67Ana0())
                break;
            if (SelftestComRS232())
                break;
        }
#endif
#endif
    }
    while (1)
    {
        Hs2ReadDINs();
        switch (ubDilSwitch)
        {
        case 0:
            break;
        case 1:
            if (SelftestBoost01())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;
        case 2:
            if (SelftestDout014())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;
#if !defined P16F628
        case 3:
            if (SelftestBoost23())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }

            break;
        case 4:
            if (SelftestDout235())
            {
                uwTimer3 = 1000;
                mTIMER_SET_TMR3RUN;
                while (mTIMER_GET_TMR3RUN)
                    ;
            }
            break;
#ifdef full
        case 5:
            if (mHS2_GET_HS2_FULL)
            {
                if (SelftestDout67Ana0())
                {
                    uwTimer3 = 1000;
                    mTIMER_SET_TMR3RUN;
                    while (mTIMER_GET_TMR3RUN)
                        ;
                }
            }
            break;
        case 6:
            if (mHS2_GET_HS2_FULL)
            {
                if (SelftestComRS232())
                {
                    uwTimer3 = 1000;
                    mTIMER_SET_TMR3RUN;
                    while (mTIMER_GET_TMR3RUN)
                        ;
                }
            }
            break;
#endif
#endif

        default:
            break;
        }
    }
}

//------------------------------------------------------------------
//
//  Funktion    : int8 SelftestBoost01( void )
//  Parameter   : -
//  Return      : 0 O.K , 1 ERR
//
//
//
//------------------------------------------------------------------
#ifdef 16F877

#ORG 0x1800

#endif

int8 SelftestBoost01(void)
{
    mHS2_SET_ENABLE_BOOSTER;
    uwTimer3 = 100;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
        ;

#ifdef P16F628

    if (DIN1)
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }
    BOOST0   = 1;
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!DIN1)
    {
        BOOST0 = 0;
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    ubTimer0 = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (DIN0)
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    BOOST1   = 1;
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!DIN0)
    {
        BOOST1 = 0;
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    while (mTIMER_GET_TMR1RUN)
        ;
    mHS2_CLR_ENABLE_BOOSTER;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

#else
    if (DIN5)
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }
    BOOST0   = 1;
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!DIN5)
    {
        BOOST0 = 0;
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    ubTimer0 = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (DIN5)
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    BOOST1   = 1;
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!DIN5)
    {
        BOOST1 = 0;
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    while (mTIMER_GET_TMR1RUN)
        ;
    mHS2_CLR_ENABLE_BOOSTER;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
#endif
    return 0;
}

//------------------------------------------------------------------
//
//  Funktion    : int8 SelftestBoost23( void )
//  Parameter   : -
//  Return      : 0 O.K , 1 ERR
//
//
//
//------------------------------------------------------------------
#ifdef 16F877

#ORG 0x1800

#endif

int8 SelftestBoost23(void)
{
#if !defined P16F628
    mHS2_SET_ENABLE_BOOSTER;
    uwTimer3 = 100;
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
        ;

    if (DIN5)
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }
    BOOST2   = 1;
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!DIN5)
    {
        BOOST2 = 0;
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    ubTimer0 = 50;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    if (DIN5)
    {
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    BOOST3   = 1;
    ubTimer1 = ubParm_PARM_BOOST;
    mTIMER_SET_TMR1RUN;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;

    while (mTIMER_GET_TMR0RUN)
        ;

    if (!DIN5)
    {
        BOOST3 = 0;
        mHS2_CLR_ENABLE_BOOSTER;
        return 1;
    }

    while (mTIMER_GET_TMR1RUN)
        ;
    mHS2_CLR_ENABLE_BOOSTER;
    ubTimer0 = 10;
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
#endif
    return 0;
}

//------------------------------------------------------------------
//
//  Funktion    : int8 SelftestDout014( void )
//  Parameter   : -
//  Return      : 0 O.K , 1 ERR
//
//
//
//------------------------------------------------------------------
#ifdef 16F877

#ORG 0x1800

#endif

int8 SelftestDout014(void)
{
#ifdef P16F628
    if (DIN0 || DIN1)
    {
        return 1;
    }
#else
    if (DIN0 || DIN1 || DIN4)
    {
        return 1;
    }
#endif
    DOUT0    = 1;
    ubTimer0 = 250; // 50ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

#ifdef P16F628

    if (!DIN0 || DIN1)
    {
        DOUT0 = 0;
        return 1;
    }

#else

    if (!DIN0 || DIN1 || DIN4)
    {
        DOUT0 = 0;
        return 1;
    }

#endif
    DOUT0    = 0;
    DOUT1    = 1;
    ubTimer0 = 250; // 50ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

#ifdef P16F628

    if (DIN0 || !DIN1)
    {
        DOUT1 = 0;
        return 1;
    }

#else

    if (DIN0 || !DIN1 || DIN4)
    {
        DOUT1 = 0;
        return 1;
    }

#endif
    DOUT1    = 0;
    DOUT4    = 1;
    ubTimer0 = 250; // 50ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

#ifdef P16F628

    if (!DIN0 || DIN1)
    {
        DOUT4 = 0;
        return 1;
    }

#else
    if (DIN0 || DIN1 || !DIN4)
    {
        DOUT4 = 0;
        return 1;
    }
#endif
    DOUT4    = 0;
    ubTimer0 = 20; // 20ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;

    return 0;
}

//------------------------------------------------------------------
//
//  Funktion    : int8 SelftestDout235( void )
//  Parameter   : -
//  Return      : 0 O.K , 1 ERR
//
//
//
//------------------------------------------------------------------
#ifdef 16F877

#ORG 0x1800

#endif

int8 SelftestDout235(void)
{
#if !defined P16F628
    if (DIN2 || DIN3 || DIN5)
    {
        return 1;
    }
    DOUT2    = 1;
    ubTimer0 = 250; // 50ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (!DIN2 || DIN3 || DIN5)
    {
        DOUT2 = 0;
        return 1;
    }
    DOUT2    = 0;
    DOUT3    = 1;
    ubTimer0 = 250; // 50ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (DIN2 || !DIN3 || DIN5)
    {
        DOUT3 = 0;
        return 1;
    }
    DOUT3 = 0;
#ifdef full
    DOUT5    = 1;
    ubTimer0 = 250; // 50ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
    if (DIN2 || DIN3 || !DIN5)
    {
        DOUT5 = 0;
        return 1;
    }
    DOUT5 = 0;
#endif
    ubTimer0 = 20; // 4ms warten
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
        ;
#endif
    return 0;
}

//------------------------------------------------------------------
//
//  Funktion    : int8 SelftestDout67( void )
//  Parameter   : -
//  Return      : 0 O.K , 1 ERR
//
//
//
//------------------------------------------------------------------
#ifdef 16F877

#ORG 0x1800

#endif

int8 SelftestDout67Ana0(void)
{
#if !defined P16F628
    DOUT6         = 0;
    DOUT7         = 0;
    uwParm_RAMPOS = 0;
    uwTimer3      = 50; // 50ms wandeln
    mTIMER_SET_TMR0RUN;
    while (mTIMER_GET_TMR0RUN)
    {
        Hs2ReadAIN0();
    }
    if ((uwParm_RAMPOS > 2100) || (uwParm_RAMPOS < 1900))
    {
        return 1;
    }
    DOUT6         = 1;
    uwParm_RAMPOS = 0;
    uwTimer3      = 50; // 50ms wandeln
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if (uwParm_RAMPOS < 3750)
    {
        DOUT6 = 0;
        return 1;
    }
    DOUT6         = 0;
    uwParm_RAMPOS = 0;
    uwTimer3      = 50; // 50ms wandeln
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if ((uwParm_RAMPOS > 2100) || (uwParm_RAMPOS < 1900))
    {
        return 1;
    }
    DOUT7         = 1;
    uwParm_RAMPOS = 0;
    uwTimer3      = 50; // 50ms wandeln
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if (uwParm_RAMPOS < 3750)
    {
        DOUT7 = 0;
        return 1;
    }
    DOUT7         = 0;
    uwParm_RAMPOS = 0;
    uwTimer3      = 50; // 50ms wandeln
    mTIMER_SET_TMR3RUN;
    while (mTIMER_GET_TMR3RUN)
    {
        Hs2ReadAIN0();
    }
    if ((uwParm_RAMPOS > 2100) || (uwParm_RAMPOS < 1900))
    {
        return 1;
    }
#endif
    return 0;
}

//------------------------------------------------------------------
//
//  Funktion    : int8 SelftestComRS232( void )
//  Parameter   : -
//  Return      :   0 O.K.
//                  1 Fehler
//
//  Überprüfung serielle Schnittstelle
//
//------------------------------------------------------------------
#ifdef 16F877

#ORG 0x1800

#endif

int8 SelftestComRS232(void)
{
#if !defined P16F628
    // Beginn init
    trisc6 = 0;    // PORT C6 = TXD
    trisc7 = 1;    // PORT C7 = RXD
    TXSTA  = 0x22; // 8 Bit, TXen, Async, Low Baud, TXempty
    RCSTA  = 0x90; // Receive 8 Bit
    SPBRG  = 0x0F; // Baudrate = 19200
    RCREG  = 0;    // Empfangsregister löschen
    spen   = 1;
    oerr   = 0;
    ferr   = 0;
    cren   = 1;
    txen   = 1;
    rcie   = 0;
    rcif   = 0;
    // Ende init

    // Erster Durchlauf

    TXREG = 0x55;

    uwTimer3 = 25; // 25ms warten bis alles übernommen
    mTIMER_SET_TMR3RUN;

    while (!trmt)
    {
        if (!mTIMER_GET_TMR3RUN)
            return 1;
    }

    uwTimer3 = 25; // 25ms warten bis alles übernommen
    mTIMER_SET_TMR3RUN;

    while (!rcif)
    {
        if (!mTIMER_GET_TMR3RUN)
            return 1;
    }

    if (RCREG != 0x55)
        return 1;

    // Zweiter Durchlauf

    TXREG = 0xAA;

    uwTimer3 = 25; // 25ms warten bis alles übernommen
    mTIMER_SET_TMR3RUN;

    while (!trmt)
    {
        if (!mTIMER_GET_TMR3RUN)
            return 1;
    }

    uwTimer3 = 25; // 25ms warten bis alles übernommen
    mTIMER_SET_TMR3RUN;

    while (!rcif)
    {
        if (!mTIMER_GET_TMR3RUN)
            return 1;
    }

    if (RCREG != 0xAA)
        return 1;
#endif
    return 0;
}

/*------------------------------ Ende: SELFTEST.C -------------------------------------*/
