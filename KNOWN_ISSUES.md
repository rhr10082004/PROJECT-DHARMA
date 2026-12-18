# Known Issues

## 2026-12-18 | Editor build verified

The UE 5.9 Win64 Development Editor build succeeded after installation of the .NET Framework 4.8 SDK and fixes to C++ naming and distance formatting. All five headless Unreal tests passed, including the forest checkpoint round trip. Asset import, navigation, gameplay and Windows packaging still need verification.

## 2026-12-17 | The Silent Grove

The campaign assembly script needs approved YoungPrince roster entries and BP_Tataka. No imported assets were present under UnrealProject/Content. Placement checks cannot verify collision, navigation, animation or gameplay.

## 2026-12-17 | Archery and forest audio

BLOCKED. Windows rejected both the Unreal rules assembly and the standalone trajectory executable. The ideal arc calculation excludes moving targets, launch position adjustments and collision. Check mesh scale, tip orientation, audio levels, subtitle overlap with any authored sequences, and save compatibility during editor verification.


## 2026-12-17 | Tataka forest

The Windows administrator must resolve the rules DLL rejection through the approved policy process. The staging importer, glTF pivots, material channels, water carving, shadows, foliage cost, collision and navigation need in-editor verification. Terrain masks are generated for layer painting. The initial material uses only the uniform ground surface. Licensed character rigs, animations, cinematic sequences and a playable forest map remain absent.

[Pixel Streaming](https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-pixel-streaming-reference) requires a running Unreal process, suitable video encoder and signalling/WebRTC infrastructure. No streaming host or paid service has been provisioned. Vercel hosts the separate Next.js prototype.


## 2026-12-16 active issues

- Code Integrity policy 0283ac0f-fff1-49ae-ada1-8a933130cad6 rejected the generated rules assembly with 0x800711C7. The second file access error is not evidence of a separate identified process.
- No production character bodies, compatible animation Blueprints, facial performances or native levels were present in the project or configured asset library. The template mannequins are unsuitable for the requested art direction. The native roster importer creates an empty data asset if none exists.
- Native input events still need final in-game menus and ability content. Native chapter travel requires real maps. Browser gameplay and keyboard mappings remain separate.
- No Windows shipping build exists. The browser showcase cannot stream an Unreal session. No GPU hosting was purchased.

On 2026-12-16 the walkthrough launcher passed offline layout checks and stopped at the same Windows policy and file access errors before generating maps. See `D:\GameDevelopment\BuildLogs\UBT_ProjectDharmaEditor_Development_20261216_195601.log`. The native HUD and editor generation steps remain unverified.

## BLOCKED — Native Unreal build and runtime

Windows Application Control rejects the generated UnrealBuildTool rules assembly at `UnrealProject/Intermediate/Build/BuildRules/ProjectDharmaModuleRules.dll` with `0x800711C7`. The build retry on 2026-12-11 also reported that the same file was in use while UBT attempted regeneration. This prevents compiling, opening, packaging, and visual validation of the native project.

Resolution requires the device owner's approved Windows security-policy workflow. No bypass is authorized or attempted.

## NOT STARTED — Native production content

As of 2026-12-15 the Unreal project's `Content` directory is empty. All ten chapter maps and production assets remain outstanding. Design-reference images are visual targets only.
