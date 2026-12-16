<#
.SYNOPSIS
    Builds ProjectDharmaEditor (RAMAYANA) with Unreal Engine 5.9 and logs output to D:\GameDevelopment\BuildLogs.
#>
param(
    [ValidateSet("Development", "Shipping")]
    [string]$Configuration = "Development"
)

$ErrorActionPreference = "Stop"
$ProjectPath = "D:\GAME DEVELOPMENT\project-dharma\UnrealProject\ProjectDharma.uproject"
$BuildBat = "C:\Users\himmp\Epic Games\UE_5.9\Engine\Build\BatchFiles\Build.bat"
$LogDir = "D:\GameDevelopment\BuildLogs"
New-Item -ItemType Directory -Path $LogDir -Force | Out-Null
$Timestamp = Get-Date -Format "yyyyMMdd_HHmmss"
$Target = if ($Configuration -eq "Shipping") { "ProjectDharma" } else { "ProjectDharmaEditor" }
$LogFile = Join-Path $LogDir "UBT_${Target}_${Configuration}_${Timestamp}.log"

if (-not (Test-Path $BuildBat)) {
    throw "Unreal Engine 5.9 Build.bat not found at $BuildBat"
}

$env:UE_LocalDataCachePath = "D:\GameDevelopment\DerivedDataCache"
Write-Output "Build log $LogFile"
& $BuildBat $Target Win64 $Configuration "-Project=$ProjectPath" -WaitMutex -FromMsBuild *>&1 | Tee-Object -FilePath $LogFile
exit $LASTEXITCODE
