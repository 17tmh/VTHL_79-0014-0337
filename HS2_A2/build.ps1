function Compile {
    param($firmware)
    
    Set-Location "$PSScriptRoot/$firmware"
    $firmware_lower = $firmware.ToLower()
    $hex_new = "$firmware_lower" + ".HEX"
    Remove-Item $hex_new 2> $null
    # Options used here are default if compiler is invoked from IDE MPLAB v8.92. Regarding the hex output file,
    # theses options have the same effect as the default options (see `Ccsc.ex +?`)
    & ../tools/PIC_Compiler_CCS_3.179/Ccsc.exe "$firmware_lower.c" +FM +DF +LN +T -A +M +Z +Y=9 +EA | Write-Host -ForegroundColor Red
    $hex_old = "$firmware_lower" + "_orig.HEX"
    $fcOutput = & fc.exe /b $hex_new $hex_old
    
    $fcOutputLines = $fcOutput -split "`n"
    if ($LastExitCode -ne 0) {
        foreach ($line in $fcOutputLines) {
            Write-Host $line -ForegroundColor Red
        }
    }
    else {
        foreach ($line in $fcOutputLines) {
            Write-Host $line -ForegroundColor Blue
        }
    }

    Set-Location $PSScriptRoot
}

$firmwares = @(
    "P0047-10"
    "P0047-33"
    "P0047-44"
    "P0047-55"
    "P0047-78"
    "P0047-89"
    "P0048-03"
    "P0048-25"
    "P0053-02"
)

Write-Host -ForegroundColor green "Starting build"

foreach ($firmware in $firmwares) {
    Write-Host -ForegroundColor green "Building: $firmware"
    Compile $firmware
}
