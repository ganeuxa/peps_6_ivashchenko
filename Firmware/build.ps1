param(
    [string]$Toolchain = 'C:/Program Files (x86)/Labcenter Electronics/Proteus 8 Professional/Tools/ARDUINO/hardware/tools/avr/bin'
)

$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    $modes = [ordered]@{
        combined   = @()
        common     = @('-DMODE_COMMON')
        individual = @('-DMODE_INDIVIDUAL')
        ramp       = @('-DMODE_RAMP')
        measures   = @('-DMODE_MEASUREMENT')
    }
    foreach ($code in 0, 64, 128, 192, 255, 247, 48, 122) {
        $modes["code_$code"] = @("-DTEST_CODE=$code")
    }
    foreach ($mode in $modes.Keys) {
        $source = 'main.c'
        if ($mode -eq 'combined') {
            $source = 'combined.c'
        }
        $defines = $modes[$mode]
        & "$Toolchain/avr-gcc.exe" -mmcu=atmega32 -DF_CPU=8000000UL -std=c11 -Os -Wall -Wextra -Werror @defines $source -o "$mode.elf"
        if ($LASTEXITCODE -ne 0) { throw "avr-gcc failed for $mode" }
        & "$Toolchain/avr-objcopy.exe" -O ihex -R .eeprom "$mode.elf" "$mode.hex"
        if ($LASTEXITCODE -ne 0) { throw "avr-objcopy failed for $mode" }
    }
} finally {
    Pop-Location
}

