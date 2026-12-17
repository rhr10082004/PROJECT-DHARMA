# RAMAYANA | Project Dharma

![RAMAYANA title poster, concept art](UnrealProject/DesignReferences/Startup/REF_01_Original_Ramayana_Poster.png)

A third-person action RPG in development for Windows using Unreal Engine 5.9. The first production milestone is a 15-30 minute chapter following Rama and Lakshmana into Tataka's forest with Vishwamitra.

**Native build blocked.** Windows Application Control rejected Unreal's rules assembly before the game module compiled. There is no verified playable chapter or standalone Windows release yet.

[Open the separate browser prototype](https://project-dharma-five.vercel.app/play) &middot; [Development status](DEVELOPMENT_STATUS.md) &middot; [Build log](BUILD_LOG.md) &middot; [Test results](TEST_RESULTS.md)

## The forest encounter

Rama must read Tataka's movements, evade falling stones and choose when to close the distance. A dust ring leaves space near its centre. In the final phase, an echo threatens both a newly marked position and a previous one. Staggering Tataka during a warning interrupts the attack.

| Area | Current evidence |
| --- | --- |
| Combat | C++ encounter, checkpoint, HUD and progression code added. Standalone timing assertions passed in MSVC. |
| Forest | Six model packs and one surface verified locally. A reproducible 504 m landscape layout includes 1,064 placements and 85 river points. |
| Archery | Original 82 cm arrow and gravity compensation. The numerical model passed 25,200 cases. Windows blocked execution of the standalone C++ test. |
| Sound | Two 36-second forest loops, four attack cues and an impact sound generated and checked offline. The in-game mix is unverified. |
| Unreal integration | Staging importer written. Editor execution, character rigs, animation, cinematics, navigation and playtesting remain outstanding. |
| Release | Vercel serves the web prototype. A native Windows package and Pixel Streaming are unavailable. |

The [campaign notes](CAMPAIGN_STATUS.md) explain the working translation and gameplay adaptations. [Art references](DESIGN_REFERENCE_MANIFEST.md) describe the visual targets. [Asset credits](ASSET_CREDITS.md) list the sources and licences.

## Native verification

Open [ProjectDharma.uproject](UnrealProject/ProjectDharma.uproject) with UE 5.9 on Windows. The PowerShell scripts use the original workstation paths for the engine and checkout. Check those paths when using another machine. Use Python 3.12 with NumPy for offline preparation and Visual Studio 2022 C++ Build Tools for the native build.

From the repository root in PowerShell, prepare the local asset library and validate the inputs.

```powershell
python -B UnrealProject/Scripts/check_sources.py
python -B UnrealProject/Scripts/fetch_forest.py
python -B UnrealProject/Scripts/build_forest_terrain.py
python -B UnrealProject/Scripts/check_forest.py
python -B UnrealProject/Scripts/check_archery.py
python -B UnrealProject/Scripts/build_arrow.py
python -B UnrealProject/Scripts/render_forest_audio.py
```

The downloader checks existing files before fetching missing data. The default source directory is `D:\GameDevelopment\AssetLibrary\Forest`. Set `PD_FOREST_SOURCE` to use a different directory. Large source files remain outside Git.

After the device administrator resolves the rules assembly block through the approved Windows policy process, run the editor verification.

```powershell
.\UnrealProject\Scripts\Verify-ProjectDharma.ps1
```

This builds the editor target, bootstraps assets, runs Unreal automation and checks the separate art review map `/Game/Dharma/Forest/L_TatakaTerrain`. Add `-CheckAyodhya` for the city content check. Logs go to `D:\GameDevelopment\BuildLogs`. See [next task](NEXT_TASK.md) and [visual validation](VISUAL_VALIDATION.md) for the remaining gameplay checks.

## Browser prototype

The Next.js and Three.js project runs independently of Unreal. Its controls, saves and test results apply only to the web version.

### Run locally

```powershell
npm install
npm run dev
```

Open `http://localhost:3000/play`.

### Controls

- WASD: move
- Shift: sprint
- Mouse click: attack
- C: switch first/third-person camera
- Escape or Journey: open menu

### Verification

```powershell
npm test
npm run build
```

### Cloud saves (optional)

The game works without an account using local browser checkpoints. To enable passwordless accounts and cross-device saves, create a Supabase project, apply `supabase/migrations/0001_initial.sql`, then add these Vercel environment variables:

```text
NEXT_PUBLIC_SUPABASE_URL
NEXT_PUBLIC_SUPABASE_ANON_KEY
```

The in-game Account panel sends a magic link and syncs a player profile after sign-in.
