param(
    [string]$EngineRoot = $env:UE_ENGINE_ROOT,
    [switch]$BuildOnly
)

$ErrorActionPreference = "Stop"
$project = (Resolve-Path (Join-Path $PSScriptRoot '..\ProjectDharma.uproject')).Path

if (-not $EngineRoot) {
    $engine = & (Join-Path $PSScriptRoot 'Find-UnrealEngine.ps1') |
        Where-Object { (Split-Path -Leaf $_.Path) -eq 'UE_5.9' } |
        Select-Object -First 1
    if ($engine) { $EngineRoot = $engine.Path }
}
if (-not $EngineRoot) {
    throw 'UE 5.9 was not found. Set UE_ENGINE_ROOT or pass -EngineRoot with the installed directory.'
}

$editor = Join-Path $EngineRoot 'Engine\Binaries\Win64\UnrealEditor.exe'
$build = Join-Path $EngineRoot 'Engine\Build\BatchFiles\Build.bat'
if (-not (Test-Path $editor) -or -not (Test-Path $build)) {
    throw "UnrealEditor.exe or Build.bat is missing under $EngineRoot."
}

& $build ProjectDharmaEditor Win64 Development "-Project=$project" -WaitMutex
if ($LASTEXITCODE -ne 0) {
    throw "ProjectDharmaEditor compilation failed with exit code $LASTEXITCODE. See the build output above."
}
if (-not $BuildOnly) {
    & $editor $project '/Engine/Maps/Entry?game=/Script/ProjectDharma.PDTrainingGameMode' -game -log
}
