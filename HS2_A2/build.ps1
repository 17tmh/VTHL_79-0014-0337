function Compile {
    param($prog)
    
    Set-Location "$PSScriptRoot/$prog"
    $prog_lower = $prog.ToLower()
    $hex_new = "$prog_lower" + ".HEX"
    Remove-Item $hex_new 2> $null
    & ../PIC_Compiler_CCS_3.179/Ccsc.exe "$prog_lower.c" +FM +DF +LN +T -A +M +Z +Y=9 +EA | Write-Host -ForegroundColor Red
    $hex_old = "$prog_lower" + "_orig.HEX"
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

$programs = @(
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

foreach ($program in $programs) {
    Write-Host -ForegroundColor green "Building: $program"
    Compile $program
}
