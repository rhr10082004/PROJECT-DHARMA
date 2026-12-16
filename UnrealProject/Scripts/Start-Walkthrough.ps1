param([switch]$ValidateOnly)
$ErrorActionPreference = "Stop"
$Root = Split-Path $PSScriptRoot -Parent
$Project = Join-Path $Root "ProjectDharma.uproject"
$Editor = "C:\Users\himmp\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor"
$Generator = Join-Path $PSScriptRoot "build_routes.py"

python -B (Join-Path $PSScriptRoot "validate_routes.py")
if ($LASTEXITCODE -ne 0) { throw "Invalid walkthrough layout" }
if ($ValidateOnly) { return }

& (Join-Path $PSScriptRoot "Build-ProjectDharma.ps1") -Configuration Development
if ($LASTEXITCODE -ne 0) { throw "Editor build failed. Map generation cancelled." }
$Log = "D:\GameDevelopment\BuildLogs\Routes_$([guid]::NewGuid()).log"
$Arguments = '"{0}" -ExecutePythonScript="{1}" -unattended -nosplash -nullrhi -abslog="{2}"' -f $Project, $Generator, $Log
$Generation = Start-Process -FilePath "$Editor-Cmd.exe" -ArgumentList $Arguments -WindowStyle Hidden -Wait -PassThru
if ($Generation.ExitCode -ne 0 -or !(Select-String -LiteralPath $Log -SimpleMatch "PD_ROUTES_READY" -Quiet)) {
    throw "Map generation failed. See $Log"
}
& "$Editor.exe" $Project "/Game/Dharma/Maps/L_Ayodhya" -game -windowed
