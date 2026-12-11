# Unreal Engine Build Status

## Verified
- Unreal source project shell: created
- C++ character, AI, boss, save, game-mode, quest, chapter, and world-checkpoint foundations: created
- Visual settings: Nanite, Lumen, Virtual Shadows, hardware ray tracing, TSR, and anti-aliasing configuration authored
- C++ build tools: Visual Studio 2022 Build Tools 14.44.35207 installed
- Epic Games Launcher: installed
- Unreal Engine 5.9: installed at `C:\Users\himmp\Epic Games\UE_5.9`

## Not yet verified
- Native C++ source has not been compiled: UnrealBuildTool is blocked by Windows Application Control when loading its generated `ProjectDharmaModuleRules.dll` (error `0x800711C7`). No security policy was bypassed.
- The project has not been launched or packaged.
- Final licensed character, environment, animation, audio and cinematics assets are not acquired.
- Windows package not produced; no Unreal packaging claim is made.

## Next exact task
1. Resolve the Application Control block through the device's approved security workflow.
2. Compile `ProjectDharmaEditor`, fix compiler/UHT errors, then launch the project.

## Ayodhya training prototype

From the repository root on Windows, run:

```powershell
.\UnrealProject\Scripts\Start-Training.ps1
```

The script builds the UE 5.9 editor target and launches a standalone training session.
Use `-BuildOnly` to check compilation without launching, or `-EngineRoot` for a
nonstandard installation. The practice arena is generated in the engine's Entry map
from primitive meshes. Launching the project normally keeps the regular game mode.

Smoke test in the training session:

1. Move and aim with the mouse. Hold right mouse to aim, then hold and release left mouse
   to fire. Check that arrows reduce the opponent's health.
2. Switch to the training sword with the wheel and test a close-range hit and a dodge.
   Wait for the opponent to close distance and confirm the attack warning precedes damage.
3. Let the opponent defeat the player and confirm the player returns to the starting checkpoint.
4. Press F5 while alive, move, and press F9. Check the saved player position and combat
   resources. The practice slot persists the player state only. Relaunch to reset the opponent.
5. Defeat the opponent and confirm the completion message appears.

This prototype is authored in C++. Native compilation and the smoke test remain pending
until the project can run on a UE 5.9 machine.
