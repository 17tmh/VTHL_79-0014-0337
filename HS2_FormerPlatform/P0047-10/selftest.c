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

//------------------------------------------------------------------
//
//  Funktion    : void Selftest( void )
//  Parameter   : -
//  Return      : -
//
//  Endlosschleife
//
//------------------------------------------------------------------

static void Selftest()
{
    while (1)
    {
        if (SelftestBoost01())
            break;
        if (SelftestDout014())
            break;

        if (SelftestBoost23())
            break;

        if (SelftestDout235())
            break;

        if (SelftestDout67Ana0())
            break;
        if (SelftestComRS232())
            break;
    }
    while (1)
        ;
}

static uint8_t SelftestBoost01()
{
    return 0;
}
static uint8_t SelftestBoost23()
{
    return 0;
}
static uint8_t SelftestDout014()
{
    mHS2_SET_DOUT_NOERROR;
    Hs2WriteDOUTs();
    uwTimer2 = 100; // 100ms warten
    mTIMER_SET_TMR2RUN;
    while (mTIMER_GET_TMR2RUN)
        ;
    Hs2ReadDINs();
    if (!mHS2_GET_DIN_RUN)
        return 1;
    mHS2_CLR_DOUT_NOERROR;
    Hs2WriteDOUTs();
    uwTimer2 = 100; // 100ms warten
    mTIMER_SET_TMR2RUN;
    while (mTIMER_GET_TMR2RUN)
        ;
    Hs2ReadDINs();
    if (mHS2_GET_DIN_RUN)
        return 1;
    while (1)
    {
        Hs2ReadDINs();
        if (!mHS2_GET_DIN_RUN)
        {
            mHS2_SET_DOUT_F_DOWN;
            mHS2_SET_DOUT_F_UP;
            mHS2_SET_DOUT_S_DOWN;
            mHS2_SET_DOUT_S_UP;
            mHS2_SET_DOUT_DOWN_HP;
            mHS2_SET_DOUT_UT;
            mHS2_SET_DOUT_READY;
            mHS2_SET_DOUT_NOERROR;
        }
        else
        {
            mHS2_CLR_DOUT0_ALL;
        }
        Hs2WriteDOUTs();
        uwTimer2 = 500; // 500ms warten
        mTIMER_SET_TMR2RUN;
        while (mTIMER_GET_TMR2RUN)
            ;
    }
}
static uint8_t SelftestDout235()
{
    return 0;
}
static uint8_t SelftestDout67Ana0()
{
    return 0;
}
static uint8_t SelftestComRS232()
{
    return 0;
}

/*------------------------------ Ende: SELFTEST.C -------------------------------------*/
