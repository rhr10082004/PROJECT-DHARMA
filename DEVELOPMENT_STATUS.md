# Development Status

## Implemented
- Next.js website and playable route
- User-supplied Ramayana campaign key art displayed unchanged on the landing page
- Procedural Three.js environment
- Third-person and first-person cameras
- Movement, sprint stamina, attack, enemy health and XP
- Ten Ramayana chapter story beats, gameplay outlines, estimated playtimes, and aligned main quests; these are not completed playable levels
- Quest HUD, local save/load and encyclopedia UI
- Zustand state, unit tests and production build
- Enemy pursuit and attack state machine
- Block, dodge, jump and weapon switching
- Player dashboard, auth guest route and API health
- Versioned local-save structure and Supabase SQL migration
- Playwright browser smoke test
- Quest completion and boss phase state
- Healing and death checkpoints; alternate endings removed so the epic's central outcomes remain canonical
- Chapter-specific procedural region palettes
- Optional passwordless Supabase account sync
- Versioned player-position persistence and in-world restoration
- Current lint, 9 unit tests, production build, and campaign-page preview validation pass
- Unreal Engine 5 project shell and C++ gameplay foundations
- Character, dual-camera, combat-state, enemy-AI, boss-phase, save, quest, chapter, and checkpoint source classes
- Mouse-and-keyboard input bindings, melee/ranged combat, parry/dodge windows, healing/reload actions, and saveable quest progression source
- UE5 rendering, Nanite, Lumen, Virtual Shadow Map, TSR, and ray tracing configuration
- Native Windows download status page
- Unreal and Visual Studio build-status documentation
- Hardcore attributes, weapon data, combat result, boss data, and Dharma-Adharma balance source foundations
- Enemy windup, telegraph, attack timer, hit, and stagger state foundations
- Character perfect-dodge, perfect-parry, healing-charge, recovery-currency, and weapon-specific stamina foundations

## External prerequisites
- Supabase live URL and public anonymous key
- Vercel account or token
- Original external character/world/audio assets
- Final licensed or original character, environment, animation and audio assets
- Five separate cinematic character portraits; none have been generated or integrated yet
- Approved resolution for Windows Application Control blocking the Unreal build-rules assembly

No FPS result or production deployment is claimed without live hardware and hosting verification.

Unreal Engine 5.9 is installed. The native editor build is currently blocked by Windows Application Control (0x800711C7); native C++ changes are not compiled or runtime-tested yet.
