# RAMAYANA | Project Dharma

[Play Night of Arrows](https://project-dharma-five.vercel.app/night) · [Open the campaign menu](https://project-dharma-five.vercel.app/) · [Browser controls](#controls)

![Browser gameplay after the first interception in Night of Arrows](docs/night-of-arrows.jpg)

## Native Windows project

A third-person action RPG in development for Windows using Unreal Engine 5.9. The first production milestone is a 15-30 minute chapter following Rama and Lakshmana into Tataka's forest with Vishwamitra.

**Editor build verified.** The UE 5.9 Win64 Development Editor build succeeded after installation of the .NET Framework 4.8 SDK and fixes to C++ naming and distance formatting. All five headless Unreal tests passed, including the forest checkpoint round trip. Asset import, navigation, gameplay and Windows packaging still need verification.

[Play the browser adventure](https://project-dharma-five.vercel.app/) &middot; [Development status](DEVELOPMENT_STATUS.md) &middot; [Build log](BUILD_LOG.md) &middot; [Test results](TEST_RESULTS.md)

## The forest encounter

[The Silent Grove implementation plan, controls and test route](docs/native-forest.md) cover the first native quest. Rama can inspect a fallen tree, confront Tataka and speak with Lakshmana for 100 XP. The source handles visiting the clearing first and resuming after victory. These interactions still need a playtest.

Rama must read Tataka's movements, evade falling stones and choose when to close the distance. A dust ring leaves space near its centre. In the final phase, an echo threatens both a newly marked position and a previous one. Staggering Tataka during a warning interrupts the attack.

| Area | Current evidence |
| --- | --- |
| Combat | C++ encounter, checkpoint, HUD and progression code added. Standalone timing assertions passed in MSVC. |
| Forest | Six model packs and one surface verified locally. A reproducible 504 m landscape layout includes 1,064 placements and 85 river points. |
| Archery | Original 82 cm arrow and gravity compensation. The numerical model passed 25,200 cases. Windows blocked execution of the standalone C++ test. |
| Sound | Two 36-second forest loops, four attack cues and an impact sound generated and checked offline. The in-game mix is unverified. |
| Unreal integration | Terrain and campaign assembly scripts written. Forest import, character rigs, animation, cinematics, navigation and playtesting remain outstanding. |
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
python -B UnrealProject/Scripts/forest_slice.py
python -B UnrealProject/Scripts/check_archery.py
python -B UnrealProject/Scripts/build_arrow.py
python -B UnrealProject/Scripts/render_forest_audio.py
```

The downloader checks existing files before fetching missing data. The default source directory is `D:\GameDevelopment\AssetLibrary\Forest`. Set `PD_FOREST_SOURCE` to use a different directory. Large source files remain outside Git.

Run the full editor verification with the .NET Framework 4.8 SDK installed in Visual Studio Build Tools.

```powershell
.\UnrealProject\Scripts\Verify-ProjectDharma.ps1
```

This builds the editor target, bootstraps assets, runs Unreal automation and checks the separate art review map `/Game/Dharma/Forest/L_TatakaTerrain`. Use `-RequireForestSlice` to require the campaign actor checks as well. Add `-CheckAyodhya` for the city content check. Logs go to `D:\GameDevelopment\BuildLogs`. See [next task](NEXT_TASK.md) and [visual validation](VISUAL_VALIDATION.md) for the remaining gameplay checks.

## Browser adventure

The Next.js and Three.js project runs independently of Unreal. Its controls, saves and test results apply only to the web version.

### Night of Arrows

[Defend Ayodhya](https://project-dharma-five.vercel.app/night) in a standalone browser archery challenge. Intercept 21 incoming fireballs over three waves before five lamps go out. Aim with the pointer or a finger, hold briefly to slow time and release. Consecutive hits multiply points up to four times. Escape pauses the action. The best score is saved locally, independently of both campaign slots.

This festival challenge is an original gameplay adaptation. The moonrise illustration is title art. The arena and characters are rendered in 3D.

### Start in Ayodhya

![Browser gameplay in the festival court](docs/ayodhya-festival.jpg)

Choose Play the story to resume your automatic checkpoint or start your first game. To start again, use Campaign menu and select New Game. Walk towards Lakshmana to start the ten-chapter story. For a side assignment, turn left from the starting path, approach Madhava, and press E. Recover the Palace seal north of the lotus pool and return it to him. The atlas reveals the location after you accept.

Follow the mint marker to the flags and press E to travel. The six compact zones connect Ayodhya, Dandaka Forest, Panchavati, Kishkindha, Setu Coast and Lanka. The atlas offers fast travel to visited regions. Return to story restores the position where you left the campaign.

The world includes twelve optional retrieval missions, twenty-four relics and eight honours. The optional missions and characters are gameplay adaptations. Visit the lotus range for timed still, moving and distance trials. Hold X or the left mouse button to draw and release to fire. Aim ahead of the moving targets. Each trial keeps the five best scores on this device. Three hits in one round complete the daily challenge, which resets at midnight UTC.

### Run locally

```powershell
npm install
npm run dev
```

Open `http://localhost:3000/play`.

### Controls

| Input | Action |
| --- | --- |
| WASD, Shift, Space | Move, sprint, jump |
| Click canvas, move mouse | Capture pointer and turn camera |
| Arrow keys | Adjust aim without pointer capture |
| E, G | Interact, follow the story path |
| B, X, L | Swap gear, draw and release, lock on in story encounters |
| C, Escape | Switch camera, pause |
| M, J, I, P, Y | Atlas, journal, inventory, honours, archery |
| Touch | Drag the open view to look and use the movement and action buttons |

### Verification

```powershell
npm test
npm run build
$env:PD_TEST_PRODUCTION="1"
npm run test:e2e -- --workers=1
```

### Cloud saves (optional)

The game works without an account using local browser checkpoints. Full checkpoints and archery results stay in local browser storage. To enable passwordless accounts and profile synchronization, create a Supabase project, apply `supabase/migrations/0001_initial.sql`, then add these Vercel environment variables:

```text
NEXT_PUBLIC_SUPABASE_URL
NEXT_PUBLIC_SUPABASE_ANON_KEY
```

The in-game Account panel sends a magic link and syncs a player profile after sign-in.
