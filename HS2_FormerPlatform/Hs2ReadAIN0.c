static void Hs2ReadAIN0()
{
    static uint16_t uwBuf[4];

    if (!adgo) // Wandlung beendet ?
    {
        uwBuf[3] = uwBuf[2]; // FIFO buffer - the hard way
        uwBuf[2] = uwBuf[1]; // ohne Pointer oder Zeiger
        uwBuf[1] = uwBuf[0];
        uwBuf[0] = ((uint16_t)ADRESH) << 8;
        uwBuf[0] += (uint16_t)ADRESL;
        adgo          = 1;                                         // Nächste Wandlung starten
        uwParm_RAMPOS = uwBuf[0] + uwBuf[1] + uwBuf[2] + uwBuf[3]; // Gleitender Mittelwert
    }
}