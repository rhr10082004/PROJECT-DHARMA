param([switch]$CheckAyodhya, [switch]$RequireForestSlice)
$ErrorActionPreference = "Stop"
$Project = Join-Path (Split-Path $PSScriptRoot -Parent) "ProjectDharma.uproject"
$Editor = "C:\Users\himmp\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor-Cmd.exe"
$LogRoot = "D:\GameDevelopment\BuildLogs"
$Run = Get-Date -Format "yyyyMMdd_HHmmss"
python -B (Join-Path $PSScriptRoot "check_sources.py")
if ($LASTEXITCODE -ne 0) { throw "Source input validation failed" }

python -B (Join-Path $PSScriptRoot "build_arrow.py")
if ($LASTEXITCODE -ne 0) { throw "Arrow generation failed" }
python -B (Join-Path $PSScriptRoot "render_forest_audio.py")
if ($LASTEXITCODE -ne 0) { throw "Forest sound generation failed" }
python -B (Join-Path $PSScriptRoot "check_forest.py")
if ($LASTEXITCODE -ne 0) { throw "Forest validation failed. See README for source preparation." }
python -B (Join-Path $PSScriptRoot "forest_slice.py")
if ($LASTEXITCODE -ne 0) { throw "Forest placement checks failed" }

& (Join-Path $PSScriptRoot "Build-ProjectDharma.ps1") -Configuration Development
if ($LASTEXITCODE -ne 0) { throw "Editor build failed. Import and automation were not started." }

$Setup = Join-Path $PSScriptRoot "setup_ramayana_project.py"
$Log = Join-Path $LogRoot "Setup_$Run.log"
$Arguments = '"{0}" -ExecutePythonScript="{1}" -unattended -nosplash -nullrhi -abslog="{2}"' -f $Project, $Setup, $Log
$Import = Start-Process -FilePath $Editor -ArgumentList $Arguments -WindowStyle Hidden -Wait -PassThru
if ($Import.ExitCode -ne 0 -or !(Select-String -LiteralPath $Log -SimpleMatch "RAMAYANA Unreal Python asset bootstrap complete." -Quiet)) {
    throw "Asset import failed. Inspect $Log"
}

$Report = Join-Path $LogRoot "Automation_$Run"
$Arguments = '"{0}" -unattended -nosplash -nullrhi -ExecCmds="Automation RunTests ProjectDharma" -TestExit="Automation Test Queue Empty" -ReportExportPath="{1}" -abslog="{1}.log"' -f $Project, $Report
$Tests = Start-Process -FilePath $Editor -ArgumentList $Arguments -WindowStyle Hidden -Wait -PassThru
$Summary = Get-Content -LiteralPath (Join-Path $Report "index.json") -Raw | ConvertFrom-Json
if ($Tests.ExitCode -ne 0 -or $Summary.succeeded -lt 5 -or $Summary.failed -ne 0 -or $Summary.notRun -gt 0) {
    throw "Automation incomplete. Inspect $Report"
}
Write-Output "Automation report $Report"

$Forest = Join-Path $PSScriptRoot "import_forest.py"
$ForestLog = Join-Path $LogRoot "Forest_$Run.log"
$Arguments = '"{0}" -ExecutePythonScript="{1}" -unattended -nosplash -abslog="{2}"' -f $Project, $Forest, $ForestLog
$Stage = Start-Process -FilePath $Editor -ArgumentList $Arguments -WindowStyle Hidden -Wait -PassThru
if ($Stage.ExitCode -ne 0 -or !(Select-String -LiteralPath $ForestLog -SimpleMatch "PD_FOREST_STAGING_PRESENT" -Quiet)) {
    throw "Forest staging failed. Inspect $ForestLog"
}
Write-Output "Forest staging checks passed. Gameplay and visual review remain separate."
if (!(Select-String -LiteralPath $ForestLog -SimpleMatch "PD_FOREST_ACTORS_PRESENT" -Quiet)) {
    if ($RequireForestSlice -or !(Select-String -LiteralPath $ForestLog -SimpleMatch "PD_FOREST_CAST_INCOMPLETE" -Quiet)) {
        throw "Forest campaign actor check incomplete. Inspect $ForestLog"
    }
    Write-Warning "The campaign forest still needs character assets. Inspect $ForestLog"
}
if (!$CheckAyodhya) { return }

$Check = Join-Path $PSScriptRoot "verify_ayodhya.py"
$ContentLog = Join-Path $LogRoot "Ayodhya_$Run.log"
$Arguments = '"{0}" -ExecutePythonScript="{1}" -unattended -nosplash -nullrhi -abslog="{2}"' -f $Project, $Check, $ContentLog
$ContentCheck = Start-Process -FilePath $Editor -ArgumentList $Arguments -WindowStyle Hidden -Wait -PassThru
if ($ContentCheck.ExitCode -ne 0 -or !(Select-String -LiteralPath $ContentLog -SimpleMatch "PD_AYODHYA_CONTENT_PRESENT" -Quiet)) {
    throw "Ayodhya content incomplete. Inspect $ContentLog"
}
Write-Output "Ayodhya asset check passed. Runtime and visual validation remain separate."
