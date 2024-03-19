function ReplaceStringsInFiles {
    param (
        [string[]]$Files,
        [string[]]$StringsToFind,
        [string[]]$Replacements
    )

    # Loop through each file
    foreach ($file in $Files) {
        # Read the content of the file
        $content = Get-Content $file -Raw

        # Loop through each string to find and its replacement
        for ($i = 0; $i -lt $StringsToFind.Count; $i++) {
            $stringToFind = $StringsToFind[$i]
            $replacement = $Replacements[$i]

            # Replace the string in the content
            $content = $content -replace [regex]::Escape($stringToFind), $replacement
        }

        # Write the modified content back to the file
        $content | Set-Content $file
        
        Write-Host "Replacement completed successfully in $file"
    }
}

function ReplaceMultilineStringInFiles {
    param (
        [string[]]$Files,
        [string]$StringToFind,
        [string]$Replacement
    )

    # Loop through each file
    foreach ($file in $Files) {
        # Read the content of the file
        $content = Get-Content $file -Raw

        # Replace the multiline string in the content
        $content = $content -replace [regex]::Escape($StringToFind), $Replacement

        # Write the modified content back to the file
        $content | Set-Content $file

        Write-Host "Replacement completed successfully in $file"
    }
}

function ReplaceRegexInFiles {
    param (
        [string[]]$Files,
        [string[]]$Patterns,
        [string[]]$Replacements
    )

    # Ensure the number of patterns matches the number of replacements
    if ($Patterns.Count -ne $Replacements.Count) {
        Write-Host "Error: The number of patterns does not match the number of replacements."
        return
    }

    # Loop through each file
    foreach ($file in $Files) {
        # Read the content of the file
        $content = Get-Content $file

        # Loop through each pattern and its replacement
        for ($i = 0; $i -lt $Patterns.Count; $i++) {
            $pattern = $Patterns[$i]
            $replacement = $Replacements[$i]

            # Replace using regex pattern in the content
            $content = $content -replace $pattern, $replacement
        }

        # Write the modified content back to the file
        $content | Set-Content $file

        Write-Host "Replacement completed successfully in $file"
    }
}

function ReplaceRegexInFiles_Raw {
    param (
        [string[]]$Files,
        [string[]]$Patterns,
        [string[]]$Replacements
    )

    # Ensure the number of patterns matches the number of replacements
    if ($Patterns.Count -ne $Replacements.Count) {
        Write-Host "Error: The number of patterns does not match the number of replacements."
        return
    }

    # Loop through each file
    foreach ($file in $Files) {
        # Read the content of the file
        $content = Get-Content $file -Raw

        # Loop through each pattern and its replacement
        for ($i = 0; $i -lt $Patterns.Count; $i++) {
            $pattern = $Patterns[$i]
            $replacement = $Replacements[$i]

            # Replace using regex pattern in the content
            $content = $content -replace $pattern, $replacement
        }

        # Write the modified content back to the file
        $content | Set-Content $file

        Write-Host "Replacement completed successfully in $file"
    }
}


$files = @(
    "P0047-10/p0047-10.c"
    "P0047-33/p0047-33.c"
    "P0047-44/p0047-44.c"
    "P0047-55/p0047-55.c"
    "P0047-78/p0047-78.c"
    "P0047-89/p0047-89.c"
    "p0048-03/p0048-03.c"
    "P0048-25/p0048-25.c"
    "P0053-02/p0053-02.c"
)

$stringToFind = @"
#define DIN0_TMP porte0
#define DIN1_TMP porte1
#define DIN2_TMP porte2
#define DIN3_TMP porta4
#define DIN4_TMP porta5
#define DIN5_TMP portc0

#define DOUT0_TMP portd5
#define DOUT1_TMP portd4
#define DOUT2_TMP portd7
#define DOUT3_TMP portd6
#define DOUT4_TMP portb4
#define DOUT5_TMP portb5
#define DOUT6_TMP portd0
#define DOUT7_TMP portd1

#define ENBOOST    portd3
#define BOOST0_TMP portb2
#define BOOST1_TMP portb3
#define BOOST2_TMP portb1
#define BOOST3_TMP portb0

#define DIP_VAL1_TMP portc5
#define DIP_VAL2_TMP portc4
#define DIP_VAL4_TMP portc3
#define DIP_VAL8_TMP portc2
"@

$replacement = ""

ReplaceMultilineStringInFiles -Files $files -StringToFind $stringToFind -Replacement $replacement

$stringToFind = @"
#define DIN0_TMP porta1
#define DIN1_TMP porta2

#define DOUT0_TMP portb5
#define DOUT1_TMP portb4
#define DOUT4_TMP portb2

#define ENBOOST    portb3
#define BOOST0_TMP portb0
#define BOOST1_TMP portb1

#define DIP_VAL1_TMP porta3
#define DIP_VAL2_TMP porta4
"@

$replacement = ""

ReplaceMultilineStringInFiles -Files $files -StringToFind $stringToFind -Replacement $replacement

$stringsToFind = @(
    "DIN0_TMP"
    "DIN1_TMP"
    "DIN2_TMP"
    "DIN3_TMP"
    "DIN4_TMP"
    "DIN5_TMP"
    "DIP_VAL1_TMP"
    "DIP_VAL2_TMP"
    "DIP_VAL4_TMP"
    "DIP_VAL8_TMP"
    "DOUT0_TMP = 1"
    "DOUT1_TMP = 1"
    "DOUT2_TMP = 1"
    "DOUT3_TMP = 1"
    "DOUT4_TMP = 1"
    "DOUT5_TMP = 1"
    "DOUT6_TMP = 1"
    "DOUT7_TMP = 1"
    "DOUT0_TMP = 0"
    "DOUT1_TMP = 0"
    "DOUT2_TMP = 0"
    "DOUT3_TMP = 0"
    "DOUT4_TMP = 0"
    "DOUT5_TMP = 0"
    "DOUT6_TMP = 0"
    "DOUT7_TMP = 0"
    "BOOST0_TMP = 1"
    "BOOST1_TMP = 1"
    "BOOST2_TMP = 1"
    "BOOST3_TMP = 1"
    "BOOST0_TMP = 0"
    "BOOST1_TMP = 0"
    "BOOST2_TMP = 0"
    "BOOST3_TMP = 0"
    "ENBOOST = 1"
    "ENBOOST = 0"
)

$replacements = @(
    "Hs2DIn_DIN0_GET()"
    "Hs2DIn_DIN1_GET()"
    "Hs2DIn_DIN2_GET()"
    "Hs2DIn_DIN3_GET()"
    "Hs2DIn_DIN4_GET()"
    "Hs2DIn_DIN5_GET()"
    "Hs2DipSwitch_DIPVAL1_GET()"
    "Hs2DipSwitch_DIPVAL2_GET()"
    "Hs2DipSwitch_DIPVAL4_GET()"
    "Hs2DipSwitch_DIPVAL8_GET()"
    "Hs2DOut_DOUT0_SET()"
    "Hs2DOut_DOUT1_SET()"
    "Hs2DOut_DOUT2_SET()"
    "Hs2DOut_DOUT3_SET()"
    "Hs2DOut_DOUT4_SET()"
    "Hs2DOut_DOUT5_SET()"
    "Hs2DOut_DOUT6_SET()"
    "Hs2DOut_DOUT7_SET()"
    "Hs2DOut_DOUT0_RESET()"
    "Hs2DOut_DOUT1_RESET()"
    "Hs2DOut_DOUT2_RESET()"
    "Hs2DOut_DOUT3_RESET()"
    "Hs2DOut_DOUT4_RESET()"
    "Hs2DOut_DOUT5_RESET()"
    "Hs2DOut_DOUT6_RESET()"
    "Hs2DOut_DOUT7_RESET()"
    "Hs2BoostOut_BOOST0_SET()"
    "Hs2BoostOut_BOOST1_SET()"
    "Hs2BoostOut_BOOST2_SET()"
    "Hs2BoostOut_BOOST3_SET()"
    "Hs2BoostOut_BOOST0_RESET()"
    "Hs2BoostOut_BOOST1_RESET()"
    "Hs2BoostOut_BOOST2_RESET()"
    "Hs2BoostOut_BOOST3_RESET()"
    "Hs2BoostOut_DISABLE()"
    "Hs2BoostOut_ENABLE()"
)

ReplaceStringsInFiles -Files $files -StringsToFind $stringsToFind -Replacements $replacements

$stringsToFind = @(
    "#include `"../16F877.h`""
    "#include `"../16F628.h`""
    "#include `"../16F874.h`""
    "#define uint8_t  int8"
    "#define uint16_t int16"
    "#int_timer0"
    "void timer0_isr()"
    "void main()"
    "DELAY_MS(250);"
    "disable_interrupts(GLOBAL);"
    "enable_interrupts(GLOBAL);"
)

$replacements = @(
    ""
    ""
    ""
    ""
    ""
    ""
    "static void timer0_isr()"
    "void main_old()"
    "HAL_Delay(250);"
    "__disable_irq();"
    "__enable_irq();"
)

ReplaceStringsInFiles -Files $files -StringsToFind $stringsToFind -Replacements $replacements

$patterns = @(
    "(?s)static void InitCpu\(\)\s*{.*?}"
    "(?s)void InitCpu\(\)\s*{.*?}"
)

$replacements = @(
    "static void InitCpu(){}"
    "void InitCpu(){}"
)

ReplaceRegexInFiles_Raw -Files $files -Patterns $patterns -Replacements $replacements

$patterns = @(
    "^#ORG.*$"
    "^#fuses.*$"
    "^#use delay.*$"
    "^#reserve.*$"
    "^#zero_ram"
    "^#SEPARATE.*$"
    "^#define HS2_FW_VERSION_MAJOR.*$"
    "^#define HS2_FW_VERSION_MINOR.*$"
    "set_timer0\(.*\);"
)

$replacements = @(
    ""
    ""
    ""
    ""
    ""
    ""
    ""
    ""
    ""
)

ReplaceRegexInFiles -Files $files -Patterns $patterns -Replacements $replacements

$stringToFind = @"
static void Hs2ReadAIN0()
{
    static uint16_t uwBuf[4];

    if (!adgo)
    {
        uwBuf[3] = uwBuf[2];
        uwBuf[2] = uwBuf[1];
        uwBuf[1] = uwBuf[0];
        uwBuf[0] = ((uint16_t)ADRESH) << 8;
        uwBuf[0] += (uint16_t)ADRESL;
        adgo = 1;
        uwParm_RAMPOS = uwBuf[0] + uwBuf[1] + uwBuf[2] + uwBuf[3];
    }
}
"@

$replacement = @"
static void Hs2ReadAIN0()
{
    static uint16_t uwBuf[4];

    uwBuf[3] = uwBuf[2];
    uwBuf[2] = uwBuf[1];
    uwBuf[1] = uwBuf[0];
    uwBuf[0] = (uint16_t)Hs2Adc_GetAin0();
        
    uwParm_RAMPOS = uwBuf[0] + uwBuf[1] + uwBuf[2] + uwBuf[3];
}
"@

ReplaceMultilineStringInFiles -Files $files -StringToFind $stringToFind -Replacement $replacement

$stringToFind = @"
static uint8_t SelftestComRS232()
{
    trisc6 = 0;
    trisc7 = 1;
    TXSTA = 0x22;
    RCSTA = 0x90;
    SPBRG = 0x0F;
    RCREG = 0;
    spen = 1;
    oerr = 0;
    ferr = 0;
    cren = 1;
    txen = 1;
    rcie = 0;
    rcif = 0;

    TXREG = 0x55;

    uwTimer3 = 25;
    mTIMER_SET_TMR3RUN;

    while (!trmt)
    {
        if (!mTIMER_GET_TMR3RUN)
            return 1;
    }

    uwTimer3 = 25;
    mTIMER_SET_TMR3RUN;

    while (!rcif)
    {
        if (!mTIMER_GET_TMR3RUN)
            return 1;
    }

    if (RCREG != 0x55)
        return 1;

    TXREG = 0xAA;

    uwTimer3 = 25;
    mTIMER_SET_TMR3RUN;

    while (!trmt)
    {
        if (!mTIMER_GET_TMR3RUN)
            return 1;
    }

    uwTimer3 = 25;
    mTIMER_SET_TMR3RUN;

    while (!rcif)
    {
        if (!mTIMER_GET_TMR3RUN)
            return 1;
    }

    if (RCREG != 0xAA)
        return 1;

    return 0;
}
"@

$replacement = @"

static uint8_t SendAndReceiveByte(uint8_t data);

static uint8_t SelftestComRS232(void)
{
    if (SendAndReceiveByte(0x55) == 1)
    {
        return 1;
    }

    if (SendAndReceiveByte(0xAA) == 1)
    {
        return 1;
    }

    return 0;
}

static uint8_t SendAndReceiveByte(uint8_t data)
{
    if(Hs2Rs232_TxHasByteToSend())
    {
        Error_Handler();
        return 1;
    }
    Hs2Rs232_TxWriteDataRegister(data);

    uwTimer3 = 25; // 25ms warten
    mTIMER_SET_TMR3RUN;

    while (!Hs2Rs232_TxIsCompleted())
    {
        if (!mTIMER_GET_TMR3RUN)
        {
            return 1;
        }
    }

    uwTimer3 = 25; // 25ms warten
    mTIMER_SET_TMR3RUN;

    while (!Hs2Rs232_RxHasByteToRead())
    {
        if (!mTIMER_GET_TMR3RUN)
        {
            return 1;
        }
    }

    if (Hs2Rs232_RxReadDataRegister() != data)
    {
        return 1;
    }

    return 0;
}
"@

ReplaceMultilineStringInFiles -Files $files -StringToFind $stringToFind -Replacement $replacement

$files = @(
    "P0047-10/p0047-10.c"
    "P0047-44/p0047-44.c"
    "P0047-55/p0047-55.c"
    "P0047-89/p0047-89.c"
)

$stringToFind = @"
static uint8_t Asy232Init(uint8_t ubBaudrate)
{
    uint8_t ubRet;

    trisc6 = 0;
    trisc7 = 1;
    TXSTA = 0x22;
    RCSTA = 0x90;

    ubRet = 0;

    switch (ubBaudrate)
    {
    case 0:
        SPBRG = 0xFF;
        break;
    case 1:
        SPBRG = 0x20;
        break;
    case 2:
        SPBRG = 0x0F;
        break;
    case 3:
        SPBRG = 0x07;
        break;
    default:
        ubRet = 1;
        break;
    }
    RCREG = 0;

    if (ubRet == 0)
    {
        mASY232_AKTIVATE_RX;
    }
    return (ubRet);
}
"@

$replacement = @"
static uint8_t Asy232Init(uint8_t ubBaudrate)
{
    return 0;
}
"@

ReplaceMultilineStringInFiles -Files $files -StringToFind $stringToFind -Replacement $replacement

$files = @(
    "P0047-78/p0047-78.c"
)

$stringToFind = @"
static uint8_t Asy232Init(uint8_t ubBaudrate)
{
    uint8_t ubDummy1;
    uint8_t ubRet;

    trisc6 = 0;
    trisc7 = 1;
    TXSTA = 0x22;
    RCSTA = 0x90;

    ubRet = 0;

    switch (ubBaudrate)
    {
    case 0:
        SPBRG = 0xFF;
        break;
    case 1:
        SPBRG = 0x20;
        break;
    case 2:
        SPBRG = 0x0F;
        break;
    case 3:
        SPBRG = 0x07;
        break;
    default:
        ubRet = 1;
        break;
    }

    mASY232_CLR_REC_INT_FLAG(ubDummy1);

    RCREG = 0;

    if (ubRet == 0)
    {
        mASY232_AKTIVATE_RX;
    }
    return (ubRet);
}
"@

$replacement = @"
static uint8_t Asy232Init(uint8_t ubBaudrate)
{
    return 0;
}
"@

ReplaceMultilineStringInFiles -Files $files -StringToFind $stringToFind -Replacement $replacement

$files = @(
    "P0047-10/p0047-10.c"
    "P0047-55/p0047-55.c"
    "P0047-89/p0047-89.c"
)

$stringToFind = @"
static void Asy232ComHandler()
{
    if (oerr)
    {
        cren = 0;
        cren = 1;
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (rcif && mASY232_GET_RX_FLAG)
    {
        ubComBuffer[mASY232_GET_INDEX_COM] = RCREG;

        ubTimer0 = 250;
        mTIMER_SET_TMR0RUN;
        mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM + 1);

        if (mASY232_GET_INDEX_COM == ASY232_PROT_LENGTH)
        {
            mASY232_CLR_RX_FLAG;
        }
    }

    if (mASY232_GET_INDEX_COM < 4 && mASY232_GET_INDEX_COM && !mTIMER_GET_TMR0RUN &&
        mASY232_GET_RX_FLAG)
    {
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (mASY232_GET_TX_FLAG)
    {
        if (!txen)
        {
            mASY232_AKTIVATE_TX;
        }
        if (trmt && (mASY232_GET_INDEX_COM))
        {
            TXREG = ubComBuffer[ASY232_PROT_LENGTH - mASY232_GET_INDEX_COM];
            mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM - 1);
        }
        if (trmt && !mASY232_GET_INDEX_COM)
        {
            mASY232_CLR_TX_FLAG;
            mASY232_AKTIVATE_RX;
            mASY232_SET_RX_FLAG;
        }
    }
}
"@


$replacement = @"
static void Asy232ComHandler()
{
    if (Hs2Rs232_RxGotOverrun())
    {
        Hs2Rs232_RxClearOverrun();
        Error_Handler();
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (Hs2Rs232_RxHasByteToRead() && mASY232_GET_RX_FLAG)
    {
        ubComBuffer[mASY232_GET_INDEX_COM] = Hs2Rs232_RxReadDataRegister();

        ubTimer0 = 250;
        mTIMER_SET_TMR0RUN;
        mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM + 1);

        if (mASY232_GET_INDEX_COM == ASY232_PROT_LENGTH)
        {
            mASY232_CLR_RX_FLAG;
        }
    }

    if (mASY232_GET_INDEX_COM < 4 && mASY232_GET_INDEX_COM && !mTIMER_GET_TMR0RUN &&
        mASY232_GET_RX_FLAG)
    {
        Error_Handler();
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (mASY232_GET_TX_FLAG)
    {
        if (!Hs2Rs232_TxHasByteToSend() && (mASY232_GET_INDEX_COM))
        {
            Hs2Rs232_TxWriteDataRegister(ubComBuffer[ASY232_PROT_LENGTH - mASY232_GET_INDEX_COM]);
            mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM - 1);
        }
        if (Hs2Rs232_TxIsCompleted() && !mASY232_GET_INDEX_COM)
        {
            mASY232_CLR_TX_FLAG;
            mASY232_SET_RX_FLAG;
        }
    }
}
"@

ReplaceMultilineStringInFiles -Files $files -StringToFind $stringToFind -Replacement $replacement

$files = @(
    "P0047-44/p0047-44.c"
)

$stringToFind = @"
static void Asy232ComHandler()
{
    if (oerr)
    {
        cren = 0;
        cren = 1;
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (rcif && mASY232_GET_RX_FLAG)
    {
        ubComBuffer[mASY232_GET_INDEX_COM] = RCREG;

        ubTimer0 = 250;
        mTIMER_SET_TMR0RUN;
        mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM + 1);

        if (mASY232_GET_INDEX_COM == ASY232_PROT_LENGTH)
        {
            mASY232_CLR_RX_FLAG;
        }
    }

    if (mASY232_GET_INDEX_COM < ASY232_PROT_LENGTH && mASY232_GET_INDEX_COM &&
        !mTIMER_GET_TMR0RUN && mASY232_GET_RX_FLAG)
    {
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (mASY232_GET_TX_FLAG)
    {
        if (!txen)
        {
            mASY232_AKTIVATE_TX;
        }
        if (trmt && (mASY232_GET_INDEX_COM))
        {
            TXREG = ubComBuffer[ASY232_PROT_LENGTH - mASY232_GET_INDEX_COM];
            mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM - 1);
        }
        if (trmt && !mASY232_GET_INDEX_COM)
        {
            mASY232_CLR_TX_FLAG;
            mASY232_AKTIVATE_RX;
            mASY232_SET_RX_FLAG;
        }
    }
}
"@

$replacement = @"
static void Asy232ComHandler()
{
    if (Hs2Rs232_RxGotOverrun())
    {
        Hs2Rs232_RxClearOverrun();
        Error_Handler();
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (Hs2Rs232_RxHasByteToRead() && mASY232_GET_RX_FLAG)
    {
        ubComBuffer[mASY232_GET_INDEX_COM] = Hs2Rs232_RxReadDataRegister();

        ubTimer0 = 250;
        mTIMER_SET_TMR0RUN;
        mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM + 1);

        if (mASY232_GET_INDEX_COM == ASY232_PROT_LENGTH)
        {
            mASY232_CLR_RX_FLAG;
        }
    }

    if (mASY232_GET_INDEX_COM < ASY232_PROT_LENGTH && mASY232_GET_INDEX_COM &&
        !mTIMER_GET_TMR0RUN && mASY232_GET_RX_FLAG)
    {
    	Error_Handler();
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (mASY232_GET_TX_FLAG)
    {
        if (!Hs2Rs232_TxHasByteToSend() && (mASY232_GET_INDEX_COM))
        {
        	Hs2Rs232_TxWriteDataRegister(ubComBuffer[ASY232_PROT_LENGTH - mASY232_GET_INDEX_COM]);
            mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM - 1);
        }
        if (Hs2Rs232_TxIsCompleted() && !mASY232_GET_INDEX_COM)
        {
            mASY232_CLR_TX_FLAG;
            mASY232_SET_RX_FLAG;
        }
    }
}
"@

ReplaceMultilineStringInFiles -Files $files -StringToFind $stringToFind -Replacement $replacement

$files = @(
    "P0047-78/p0047-78.c"
)

$stringToFind = @"
static void Asy232ComHandler()
{
    uint8_t ubDummy2;

    if (oerr)
    {
        cren = 0;
        cren = 1;
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (rcif && mASY232_GET_RX_FLAG)
    {
        if ((ubParm_MODE & 0x8))
            mHS2_CLR_DOUT_ACK;

        ubComBuffer[mASY232_GET_INDEX_COM] = RCREG;

        ubTimer0 = 50;
        mTIMER_SET_TMR0RUN;
        mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM + 1);

        if (mASY232_GET_INDEX_COM == ASY232_PROT_LENGTH)
        {
            mASY232_CLR_RX_FLAG;
        }
    }
    else if (rcif)
    {
        mASY232_CLR_REC_INT_FLAG(ubDummy2);
    }

    if (mASY232_GET_INDEX_COM < ASY232_PROT_LENGTH && mASY232_GET_INDEX_COM &&
        !mTIMER_GET_TMR0RUN && mASY232_GET_RX_FLAG)
    {
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (mASY232_GET_TX_FLAG)
    {
        if (!txen)
        {
            mASY232_AKTIVATE_TX;
        }
        if (trmt && (mASY232_GET_INDEX_COM))
        {
            TXREG = ubComBuffer[ASY232_PROT_LENGTH - mASY232_GET_INDEX_COM];
            mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM - 1);
        }
        if (trmt && !mASY232_GET_INDEX_COM)
        {
            mASY232_CLR_TX_FLAG;
            mASY232_AKTIVATE_RX;
            mASY232_SET_RX_FLAG;
        }
    }
}
"@

$replacement = @"
static void Asy232ComHandler()
{
    uint8_t ubDummy2;

    if (Hs2Rs232_RxGotOverrun())
    {
        Hs2Rs232_RxClearOverrun();
        Error_Handler();
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (Hs2Rs232_RxHasByteToRead() && mASY232_GET_RX_FLAG)
    {
        if ((ubParm_MODE & 0x8))
            mHS2_CLR_DOUT_ACK;

        ubComBuffer[mASY232_GET_INDEX_COM] = Hs2Rs232_RxReadDataRegister();

        ubTimer0 = 50;
        mTIMER_SET_TMR0RUN;
        mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM + 1);

        if (mASY232_GET_INDEX_COM == ASY232_PROT_LENGTH)
        {
            mASY232_CLR_RX_FLAG;
        }
    }
    else if (Hs2Rs232_RxHasByteToRead())
    {
        mASY232_CLR_REC_INT_FLAG(ubDummy2);
    }

    if (mASY232_GET_INDEX_COM < ASY232_PROT_LENGTH && mASY232_GET_INDEX_COM &&
        !mTIMER_GET_TMR0RUN && mASY232_GET_RX_FLAG)
    {
    	Error_Handler();
        mASY232_CLR_INDEX_COM;
        mASY232_SET_ERR_COM_FLAG;
    }

    if (mASY232_GET_TX_FLAG)
    {
        if (!Hs2Rs232_TxHasByteToSend() && (mASY232_GET_INDEX_COM))
        {
        	Hs2Rs232_TxWriteDataRegister(ubComBuffer[ASY232_PROT_LENGTH - mASY232_GET_INDEX_COM]);
            mASY232_SET_INDEX_COM(mASY232_GET_INDEX_COM - 1);
        }
        if (Hs2Rs232_TxIsCompleted() && !mASY232_GET_INDEX_COM)
        {
            mASY232_CLR_TX_FLAG;
            mASY232_SET_RX_FLAG;
        }
    }
}
"@

ReplaceMultilineStringInFiles -Files $files -StringToFind $stringToFind -Replacement $replacement

$files = @(
    "P0047-10/p0047-10.c"
    "P0047-55/p0047-55.c"
    "P0047-89/p0047-89.c"
    "P0047-78/p0047-78.c"
    "P0047-44/p0047-44.c"
)

$stringsToFind = @(
    "ubParm_"
    "uwParm_"
)

$replacements = @(
    "objDir.ubParm_"
    "objDir.uwParm_"
)

ReplaceStringsInFiles -Files $files -StringsToFind $stringsToFind -Replacements $replacements

$stringToFind = @"
// ObjDir Start
uint8_t  objDir.ubParm_CMD0;
uint8_t  objDir.ubParm_res01;
uint8_t  objDir.ubParm_PARM0;
uint8_t  objDir.ubParm_res03;
uint8_t  objDir.ubParm_res04;
uint8_t  objDir.ubParm_SPC_DAT;
uint8_t  objDir.ubParm_MODE;
uint8_t  objDir.ubParm_FLAG0;
uint8_t  objDir.ubParm_STATUS0;
uint8_t  objDir.ubParm_STATUS1;
uint16_t objDir.uwParm_RAMPOS;
uint8_t  objDir.ubParm_DIN0;
uint8_t  objDir.ubParm_UTREACHED;
uint8_t  objDir.ubParm_DOUT0;
uint8_t  objDir.ubParm_BOOSTREQ;
uint16_t objDir.uwParm_POS1;
uint16_t objDir.uwParm_POS2;
uint16_t objDir.uwParm_POS5;
uint16_t objDir.uwParm_POS6;
uint8_t  objDir.ubParm_TIME2;
uint8_t  objDir.ubParm_PARM_BOOST;
uint8_t  objDir.ubParm_PARM_OT1;
uint8_t  objDir.ubParm_PARM_UT1;
uint8_t  objDir.ubParm_PARM_OT2;
uint8_t  objDir.ubParm_PARM_UT2;
uint16_t objDir.uwParm_POS_OT;
// ObjDir End
"@

$replacement = @"
typedef struct __packed ObjDir_t_tag
{
    // ObjDir Start
    uint8_t  ubParm_CMD0;
    uint8_t  ubParm_res01;
    uint8_t  ubParm_PARM0;
    uint8_t  ubParm_res03;
    uint8_t  ubParm_res04;
    uint8_t  ubParm_SPC_DAT;
    uint8_t  ubParm_MODE;
    uint8_t  ubParm_FLAG0;
    uint8_t  ubParm_STATUS0;
    uint8_t  ubParm_STATUS1;
    uint16_t uwParm_RAMPOS;
    uint8_t  ubParm_DIN0;
    uint8_t  ubParm_UTREACHED;
    uint8_t  ubParm_DOUT0;
    uint8_t  ubParm_BOOSTREQ;
    uint16_t uwParm_POS1;
    uint16_t uwParm_POS2;
    uint16_t uwParm_POS5;
    uint16_t uwParm_POS6;
    uint8_t  ubParm_TIME2;
    uint8_t  ubParm_PARM_BOOST;
    uint8_t  ubParm_PARM_OT1;
    uint8_t  ubParm_PARM_UT1;
    uint8_t  ubParm_PARM_OT2;
    uint8_t  ubParm_PARM_UT2;
    uint16_t uwParm_POS_OT;
    // ObjDir End
} ObjDir_t;

static ObjDir_t objDir;
"@

ReplaceMultilineStringInFiles -Files $files -StringToFind $stringToFind -Replacement $replacement









