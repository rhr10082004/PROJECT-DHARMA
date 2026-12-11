# Test Results

| Date | Scope | Command | Result | Evidence / limitation |
|---|---|---|---|---|
| 2026-12-15 | Native source inspection | PowerShell source checks | PASSED | Ten sequential chapter definitions, one save write site, checkpoint assignment before write and chapter application before autosave. No runtime coverage. |
| 2026-12-15 | Native editor and automation | Development build | BLOCKED | 0x800711C7 and sharing violation before C++ compilation. Expanded campaign, quest and lore tests could not run. |
| 2026-12-11 | Browser prototype unit tests | `npm test` | PASSED | Vitest: 10/10 tests passed. |
| 2026-12-11 | Browser prototype production build | `npm run build` | PASSED | Next.js compiled, type-checked, and generated all reported routes. |
| 2026-12-11 | Native Unreal editor build | `Build-ProjectDharma.ps1 -Configuration Development` | BLOCKED | Windows Application Control rejected `ProjectDharmaModuleRules.dll` (`0x800711C7`); no native runtime test is valid until this is resolved. |

No native visual, gameplay, packaging, or performance result is claimed.
