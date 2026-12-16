# Test Results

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
