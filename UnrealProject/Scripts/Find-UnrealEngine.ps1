$roots = @(
    "C:\Program Files\Epic Games",
    (Join-Path $env:USERPROFILE "Epic Games"),
    "D:\Epic Games",
    "C:\Epic Games"
)
foreach ($root in $roots) {
    Get-ChildItem $root -Directory -ErrorAction SilentlyContinue |
        Where-Object { $_.Name -like "UE_*" -or $_.Name -like "UE5*" } |
        ForEach-Object {
            $editor = Join-Path $_.FullName "Engine\Binaries\Win64\UnrealEditor.exe"
            if (Test-Path $editor) { [PSCustomObject]@{Path=$_.FullName;Editor=$editor} }
        }
}
