# Asset Credits & Licensing — PROJECT DHARMA (RAMAYANA)

## 2026-12-17 | Archery and forest audio

Original procedural art and sound for this repository. build_arrow.py creates a 2,554-triangle cane arrow with a beveled iron head, brass bindings and three vanes. render_forest_audio.py synthesizes canopy and stream loops, four warning cues and one impact. No sampled recordings or commercial game assets were used. Generated files stay in the local Forest source directory.


## 2026-12-17 | Tataka forest

Poly Haven [CC0](https://polyhaven.com/license) source files for forest staging. The download script resolves the original API records. [SHA-256 inventory](UnrealProject/Scripts/forest_sources.json) pins the reviewed files. Local source folder is D:/GameDevelopment/AssetLibrary/Forest.

- [forest_ground_04](https://polyhaven.com/a/forest_ground_04)
- [root_cluster_01](https://polyhaven.com/a/root_cluster_01)
- [rock_moss_set_01](https://polyhaven.com/a/rock_moss_set_01)
- [dead_tree_trunk](https://polyhaven.com/a/dead_tree_trunk)
- [fern_02](https://polyhaven.com/a/fern_02)
- [island_tree_01](https://polyhaven.com/a/island_tree_01)
- [island_tree_02](https://polyhaven.com/a/island_tree_02)


## Native Unreal Engine Project (`UnrealProject/`)

| Asset / Reference | Source | License | Usage & Status |
|---|---|---|---|
| `REF_05_Original_Ramayana_Poster.png` (`public/assets/project-dharma-key-art.png`) | Owner-supplied artwork | Project Owner | Startup screen key-art visual reference & source texture (`Startup/REF_01_Original_Ramayana_Poster.png`) |
| `REF_01_Forest_Exploration.png`, `REF_02_Hanuman_Boss_Combat.png`, `REF_03_Ayodhya_Open_World.png`, `REF_04_Lanka_Archery_Combat.png`, `REF_06_Forest_Visual_Quality_Target.png`, `REF_07_Ayodhya_Visual_Quality_Target.png` | Owner-supplied visual targets | Project Owner | Non-playable visual quality targets in `UnrealProject/DesignReferences/` |
| Native C++ Gameplay Systems (`Source/ProjectDharma/`) | Original implementation for PROJECT DHARMA | Project Repository License | Player, camera, combat, archery, astras, progression, inventory, AI, bosses, companions, NPCs, campaign, codex, audio, settings, UMG bases, automation tests |
| Production 3D Characters (MetaHuman / Custom Vanara / Boss Rigs), Environments, Animations, Audio | Pending acquisition / creation | Pending verification | `NOT STARTED` — awaiting unblocked UE 5.9 Editor/UBT build and authorized Fab/MetaHuman/Blender import |

## Legacy Browser Prototype (`public/assets/`)

Ayodhya uses Poly Haven's [Venice Sunset HDRI](https://polyhaven.com/a/venice_sunset) for indirect lighting, [Sandstone Blocks 05](https://polyhaven.com/a/sandstone_blocks_05) for masonry and the [Fabric Pattern 07](https://polyhaven.com/a/fabric_pattern_07) normal map for clothing. All three assets are [CC0](https://polyhaven.com/license).

The forest uses Poly Haven's 1K diffuse and OpenGL normal maps for [Forest Ground 04](https://polyhaven.com/a/forest_ground_04), [Bark Brown 02](https://polyhaven.com/a/bark_brown_02) and [Rock Ground](https://polyhaven.com/a/rock_ground) under [CC0](https://polyhaven.com/license).

| Asset | Source | License | Usage |
|---|---|---|---|
| `Enemy.glb` (`RobotExpressive`) | [Three.js example](https://github.com/mrdoob/three.js/tree/dev/examples/models/gltf/RobotExpressive); Tomas Laulhe (Quaternius), Don McCurdy | CC0 1.0 | Legacy Three.js browser prototype only (excluded from native Unreal deliverables) |

No proprietary assets from reference titles (*GTA VI*, *Black Myth: Wukong*, *God of War Ragnarök*, *Valorant*) are copied or included.

## 2026-12-16 additions

- Sarayu at Dawn is an original instrumental loop synthesized for this project by UnrealProject/Scripts/render_score.py with NumPy and no sampled recordings. The 32-second stereo PCM file at public/assets/sarayu-at-dawn.wav is used by the browser menu and is the source for the native SoundWave import.
- The native importer uses the four existing Poly Haven CC0 color and normal map pairs listed above. It converts the normal map green channel for Unreal. Roughness constants are authored estimates. Native material rendering remains unverified.
- The two files in UnrealProject/DesignReferences/Rejected are browser screenshots from this project. They are excluded from runtime content.

## Moonrise browser edition

The original title illustration in `public/assets/moonrise.webp` was generated with OpenAI image generation for Project Dharma. The earlier owner-supplied poster remains in the project. Festival lights, sky shading, archery effects and game logic were authored for this version.
