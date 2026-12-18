# Test Results

## 2026-12-18 | Editor build verified

The UE 5.9 Win64 Development Editor build succeeded after installation of the .NET Framework 4.8 SDK and fixes to C++ naming and distance formatting. All five headless Unreal tests passed, including the forest checkpoint round trip. Asset import, navigation, gameplay and Windows packaging still need verification. Logs under D:/GameDevelopment/BuildLogs include UBT_ProjectDharmaEditor_Development_20261218_221320.log and Automation_20261218_221626/index.json. The report shows 5 passed, 0 failed, 0 skipped and 0 with warnings.

## 2026-12-17 | The Silent Grove

MSVC /Zs accepted 18 grove and 11 encounter timing assertions. Source, forest, three spawn sites, fallen tree and 25,200 ideal trajectories passed offline checks. Five Unreal tests await a successful editor build.

## 2026-12-17 | Archery and forest audio

TESTED offline. Two generations produced identical SHA-256 hashes for all seven 48 kHz 16-bit WAVs and the GLB. PCM readback and loop boundary checks passed. Three.js GLTFLoader read an 82 cm shaft and point. The separate NumPy check passed 25,200 ideal shots from 0.5 to 50 m. MSVC /W4 /WX compiled test_archery.cpp and the timing assertions. Running the native executable was BLOCKED. Source and forest checks passed.


## 2026-12-17 | Tataka forest

Offline checks passed for seven reference digests, menu inputs, 31 bindings, 32-second PCM, source textures and education tags. check_forest.py verified 189,036,552 bytes against SHA-256, 14 meshes with 3,068,038 source triangles, 1,064 placement origins, four normalized weight masks and 85 descending river samples. Placement checks cover origins only. MSVC C++20 /W4 /WX /Zs accepted the standalone timing assertions covering interruptions, avoidance and single resolution. Unreal automation, rendered frames, frame times and gameplay remain unverified.


## 2026-12-16

- PASS for browser commit 44cd717. TypeScript and the production Next.js build passed. Vitest passed 19 tests. Playwright passed two tests on the local production server with PD_TEST_PRODUCTION=1. These checked the landing and play routes, audio playback, muting, return to title, save availability and chapter unlocking.
- PASS for offline input checks. python -B UnrealProject/Scripts/check_sources.py verified seven source hashes, poster equality, two browser capture paths, PCM format, 31 input bindings against handlers, four JPEG pairs and six objective tags. PowerShell parsing passed. validate_routes.py verified ten diagnostic layouts and 30 discs.
- BLOCKED for UE. Verify-ProjectDharma.ps1 stopped before compiler invocation. Four authored UE automation tests, import scripts and content inspection have not run inside the editor. No native performance result is available.

| Date | Scope | Command | Result | Evidence / limitation |
|---|---|---|---|---|
| 2026-12-15 | Native source inspection | PowerShell source checks | PASSED | Ten sequential chapter definitions, one save write site, checkpoint assignment before write and chapter application before autosave. No runtime coverage. |
| 2026-12-15 | Native editor and automation | Development build | BLOCKED | 0x800711C7 and sharing violation before C++ compilation. Expanded campaign, quest and lore tests could not run. |
| 2026-12-11 | Browser prototype unit tests | `npm test` | PASSED | Vitest: 10/10 tests passed. |
| 2026-12-11 | Browser prototype production build | `npm run build` | PASSED | Next.js compiled, type-checked, and generated all reported routes. |
| 2026-12-11 | Native Unreal editor build | `Build-ProjectDharma.ps1 -Configuration Development` | BLOCKED | Windows Application Control rejected `ProjectDharmaModuleRules.dll` (`0x800711C7`); no native runtime test is valid until this is resolved. |

No native visual, gameplay, packaging, or performance result is claimed.
