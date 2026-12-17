# Build Log

## 2026-12-17 | The Silent Grove

UnrealBuildTool stopped at ProjectDharmaModuleRules.dll with 0x800711C7 before game compilation. See D:/GameDevelopment/BuildLogs/UBT_ProjectDharmaEditor_Development_20261217_165818.log. The subsequent forest changes remain uncompiled in UE.

## 2026-12-17 | Archery and forest audio

BLOCKED. D:/GameDevelopment/BuildLogs/UBT_ProjectDharmaEditor_Development_20261217_150450.log records 0x800711C7 before game compilation. The separate trajectory harness compiled with MSVC. Code Integrity event 3077 blocked its executable under the same policy. No editor import, automation, capture or shipping run.


## 2026-12-17 | Tataka forest

The December 16 editor retry ended with OtherCompilationError. Windows Application Control rejected ProjectDharmaModuleRules.dll (0x800711C7), followed by a file-in-use error. See D:/GameDevelopment/BuildLogs/UBT_ProjectDharmaEditor_Development_20261216_222000.log. Unreal C++ compilation did not start. Subsequent source and renderer changes remain unbuilt. No package was generated.


## 2026-12-16 native verification

UE 5.9.0 build 61469031, Visual Studio 2022 Build Tools with x64 C++ and Windows SDK 10.0.26100.0 detected. The Development editor build stopped at the generated rules assembly. Code Integrity confirmed a signing policy rejection. UBT then encountered a file-in-use exception. No editor import, compilation, automation, runtime or package was produced.

- D:\GameDevelopment\BuildLogs\UBT_ProjectDharmaEditor_Development_20261216_215929.log
- D:\GameDevelopment\BuildLogs\UBT_ProjectDharmaEditor_Development_20261216_220924.log

Further changes to the character roster and education sequence received offline checks only. The build helper now selects the game target for Shipping and the editor target for Development. Building a target does not cook or package the project.

## 2026-12-15 — Native editor retries

Both Development builds stopped before C++ compilation. Windows Code Integrity event 3077 at 00:33:17 identified ProjectDharmaModuleRules.dll and policy {0283ac0f-fff1-49ae-ada1-8a933130cad6}. UBT reported 0x800711C7 followed by a sharing violation on regeneration. The retry after save and campaign changes produced the same errors. No policy changes were made.

Latest log: `D:\GameDevelopment\BuildLogs\UBT_ProjectDharmaEditor_Development_20261215_003442.log`.

## 2026-12-11 — Native editor build retry

- Command: `UnrealProject/Scripts/Build-ProjectDharma.ps1 -Configuration Development`
- Target: `ProjectDharmaEditor Win64 Development`
- Result: `BLOCKED`
- Evidence: UnrealBuildTool could not load `UnrealProject/Intermediate/Build/BuildRules/ProjectDharmaModuleRules.dll` because Windows Application Control rejected it (`0x800711C7`). It then could not recreate that assembly because another process held the file.
- No security policy, file-signature, or access-control bypass was attempted.

## 2026-12-11 — Browser prototype checks

- `npm test`: `PASSED` — 10 unit tests across 1 test file.
- `npm run build`: `PASSED` — Next.js production build completed and generated 12 routes.
- These results apply only to the separate browser prototype; they do not verify a native Unreal build or gameplay.
