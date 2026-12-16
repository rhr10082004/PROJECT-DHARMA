# Unreal Engine Build Status

## 2026-12-16

BLOCKED at ProjectDharmaModuleRules.dll with Windows Application Control 0x800711C7. See ../BUILD_LOG.md and ../NEXT_TASK.md. No compiled project modules, native automation results or packaged game were produced.

## Verified
- Unreal source project shell: created
- C++ character, AI, boss, save, game-mode, quest, chapter, and world-checkpoint foundations: created
- Visual settings: Nanite, Lumen, Virtual Shadows, hardware ray tracing, TSR, and anti-aliasing configuration authored
- C++ build tools: Visual Studio 2022 Build Tools 14.44.35207 installed
- Epic Games Launcher: installed
- Unreal Engine 5.9: installed at `C:\Users\himmp\Epic Games\UE_5.9`

## Not yet verified
- Native C++ source has not been compiled: UnrealBuildTool is blocked by Windows Application Control when loading its generated `ProjectDharmaModuleRules.dll` (error `0x800711C7`). No security policy was bypassed.
- Windows Code Integrity Operational events 3077 and 3033 confirm the block: UE 5.9's `dotnet.exe` was denied loading the generated module-rules DLL under policy `{0283ac0f-fff1-49ae-ada1-8a933130cad6}`. This is a device policy block, not a compiler diagnostic.
- The project has not been launched or packaged.
- Final licensed character, environment, animation, audio and cinematics assets are not acquired.
- Windows package not produced; no Unreal packaging claim is made.

## Native content audit
- The existing `ProjectDharma.uproject` is configured for Unreal Engine 5.9 and has the display name `RAMAYANA`. The open Unreal Editor is using the separate C: project, not this D: project.
- The project has no `Content` directory, project maps, or `.umap`, `.uasset`, FBX, GLB, or Blender assets. No skeletal meshes, animation Blueprints, materials, or playable Ayodhya level are present.
- The owner selected this D: C++ project as authoritative. The separate active C: `RAMAYANA.uproject` was left untouched; its Content contains two demo/template maps and no project Source module, so it was not treated as this game's project.
- The DesignReferences images are visual targets only. The browser prototype's GLB files have not been imported into Unreal or treated as licensed game assets.
- Fab is reachable but the current browser session is signed out. No candidate assets have been claimed, downloaded, or imported; no purchase was made.

## Next exact task
1. Resolve the Application Control block through the device's approved security workflow.
2. Compile `ProjectDharmaEditor`, fix compiler/UHT errors, then launch the project.

## RAMAYANA campaign update
- The project display title is RAMAYANA; the `ProjectDharma` module and project filename are retained for compatibility.
- Ten chapter identifiers have been added while retaining the old serialized enum values. These are identifiers only, not playable levels or completed story content.
- The starter bow and sword have training names; the bow is equipped initially. Combat source changes guard delayed hits and dodge recovery and check line of sight. These changes are not compiled or play-tested.
- A key-art image exists at `public/assets/project-dharma-key-art.png`; its provenance and identity as the requested original promotional artwork have not been verified. It has not been integrated into a native startup screen.
- Four gameplay reference concepts exist in `UnrealProject/DesignReferences/` and are documented as visual targets, not 3D assets or gameplay screenshots.
- Native save and chapter progression support now clamps at chapter 10; the character spring arm includes a shoulder offset and camera collision settings.
- Build retry: UnrealBuildTool failed loading `Intermediate/Build/BuildRules/ProjectDharmaModuleRules.dll` with Application Control error `0x800711C7`. An authorized device policy change is required; no policy bypass was attempted.
