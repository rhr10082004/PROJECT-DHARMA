# Known Issues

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
