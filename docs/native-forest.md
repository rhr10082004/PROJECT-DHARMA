# RAMAYANA | Native forest implementation plan

## 2026-12-18 | Editor build verified

The UE 5.9 Win64 Development Editor build succeeded after installation of the .NET Framework 4.8 SDK and fixes to C++ naming and distance formatting. All five headless Unreal tests passed, including the forest checkpoint round trip. Asset import, navigation, gameplay and Windows packaging still need verification.

## Scope and acceptance

The first Windows slice follows Rama and Lakshmana along the trail to Tataka's grove. The investigation and brother-to-brother exchange are original dramatic additions. This is an early journey with Vishwamitra. L_DandakaForest is a legacy package name. Clearing the grove must not complete the entire chapter.

| Step | Implementation | Evidence required |
| --- | --- | --- |
| 1. Separate delivery | Retain the existing UE 5.9 project alongside Next.js. Use the same game identity and original title poster. Preserve /play, /night and /download. | Confirm web assets load, native dependencies resolve and user files remain intact. |
| 2. Forest content | Verify the six CC0 packs, 2K material, generated Landscape, river, arrow and seven sounds. Keep the art review map separate. Place PlayerStart, Lakshmana, the trail clue, and a rigged Tataka on a copy. | Run editor import. Check the player starts on the path, collision is walkable, the water follows its bed and the arena has navigable cover. |
| 3. Quest and combat | Connect the fallen tree, boss defeat and conversation to the existing quest subsystem. Read the next objective from saved progress. Allow a player who went straight to the boss to finish. Register checkpoints and reward the conversation once. | Test ordering, bypass, duplicate events, save recovery, boss retry, aim, melee and interruption. |
| 4. Presentation | Use the character roster for YoungPrince Rama and Lakshmana. Require approved skeletal animation, Tataka performance and two Level Sequences for final art validation. Keep warning effects readable at both echo positions. | Capture real gameplay at 1080p, check camera clipping and subtitle timing, measure frame times, and time the full run. |
| 5. Release | Run editor automation, cook Windows Shipping, launch outside the editor, then publish a versioned artifact and checksum through the existing download page. | A clean installation must start, save, quit and resume before the download link goes live. |

## Portal boundary

The website remains a Next.js application with separate browser modes, local checkpoints and optional Supabase profile sync. The Windows build uses Unreal SaveGame and does not consume web JSON, credentials or scores. Vercel serves the portal. Release metadata should include a build identifier, HTTPS artifact URL, SHA-256, file size and minimum tested hardware. Publish no installer until the independent launch check passes. Keep Unreal Content and build caches out of the web bundle.

## Workstation

Use the [root setup instructions](../README.md#native-verification) for Windows, Python, NumPy, UE 5.9, Visual Studio 2022 and storage paths. The editor scripts rely on Editor Scripting Utilities, Unreal Python, Water, Landscape and Interchange. Renderer settings target DX12 and SM6. Run the native build through the normal Windows policy process.

The test path is a direct launch of L_DandakaForest in Play In Editor. Its checkpoint slot is RamayanaForestReview. Campaign travel and campaign saves remain separate. The forest map must not contain diagnostic Route1 markers.

## Phase boundary

Stay on this slice until the runtime evidence exists. Subsequent work proceeds through progression and enemy variants, region expansion, then cinematic, sound and performance review. No extension to another chapter is needed for forest acceptance.


## Assembly and test route

1. Prepare the forest using the README commands. Run `python -B UnrealProject/Scripts/forest_slice.py` to check the clue, spawn slopes, prop spacing and river clearance. These checks use terrain samples and prop origins. Mesh collision needs the editor.
2. After the first editor bootstrap, populate `/Game/Dharma/Characters/DA_Roster` with approved Rama and Lakshmana bodies and animation classes for YoungPrince. Configure `/Game/Dharma/Characters/BP_Tataka` as a PDTataka subclass with a skeletal mesh and animation class. Retain licence records for each. Add the introduction and farewell sequences before cinematic review.
3. Run `powershell.exe -NoProfile -File UnrealProject/Scripts/Verify-ProjectDharma.ps1 -RequireForestSlice`. The importer uses L_TatakaTerrain as a template only when the campaign level is absent. Existing levels are checked in place. An artist maintaining an existing level must provide one PlayerStart, navigation bounds and exactly one actor each with tags Grove.Tree (static mesh), Grove.Lakshmana (PDCompanionCharacter) and Grove.Tataka (PDTataka). Inspect the navigation brush, build paths and check companion movement from the trail to the arena.
4. Open `/Game/Dharma/Maps/L_DandakaForest` directly in a fresh editor session. Play from PlayerStart. WASD moves, mouse looks, Shift sprints, Space jumps, Ctrl dodges and Alt guards or parries. Use the wheel while idle to swap weapons, middle click to lock, right click to aim or heavy attack, and left click for a light attack or to draw and release the bow. R nocks, F finishes and H heals.
5. Follow the marker to the fallen tree and press E within 3.25 m. Stop play and relaunch to check the investigation persists. Approach the clearing and test a strong arrow during Stonefall. A ranged hit from Rama dealing at least 60 damage should interrupt the warning. Compare a light shot, a late shot and a dodge. Verify death and retry.
6. Defeat Tataka and reload before speaking with Lakshmana. Check Tataka stays defeated and spent arrows stay spent. Press E by Lakshmana twice and check that XP increases only once by 100. Reload again and confirm the quest remains complete. Repeat on a fresh review slot, going directly to the clearing. Keep campaign saves separate.

## Evidence on 17 December 2026

MSVC evaluated 18 quest and counter assertions and 11 encounter timing assertions with /Zs. Offline checks located Grove_0020 and verified three spawn positions on the 505 by 505 heightmap. Windows Application Control stopped UnrealBuildTool before module compilation. The five editor tests, including ProjectDharma.Forest.SaveAfterVictory, map assembly, play route and packaging are pending. UnrealProject/Content contained no imported assets at inspection.
