# Known Issues

On 2026-12-16 the walkthrough launcher passed offline layout checks and stopped at the same Windows policy and file access errors before generating maps. See `D:\GameDevelopment\BuildLogs\UBT_ProjectDharmaEditor_Development_20261216_195601.log`. The native HUD and editor generation steps remain unverified.

## BLOCKED — Native Unreal build and runtime

Windows Application Control rejects the generated UnrealBuildTool rules assembly at `UnrealProject/Intermediate/Build/BuildRules/ProjectDharmaModuleRules.dll` with `0x800711C7`. The build retry on 2026-12-11 also reported that the same file was in use while UBT attempted regeneration. This prevents compiling, opening, packaging, and visual validation of the native project.

Resolution requires the device owner's approved Windows security-policy workflow. No bypass is authorized or attempted.

## NOT STARTED — Native production content

As of 2026-12-15 the Unreal project's `Content` directory is empty. All ten chapter maps and production assets remain outstanding. Design-reference images are visual targets only.
