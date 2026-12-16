# Next task

## 2026-12-16 checkpoint

The existing Unreal project remains blocked before C++ compilation. Windows Code Integrity rejected ProjectDharmaModuleRules.dll under application control policy 0283ac0f-fff1-49ae-ada1-8a933130cad6. The device owner or administrator must resolve this through the approved policy process. Leave policy and signing enforcement intact.

After the policy change, run the following from the repository root.

    .\UnrealProject\Scripts\Verify-ProjectDharma.ps1

This runs offline source checks, builds ProjectDharmaEditor, imports startup assets and materials, runs four automation tests and checks the Ayodhya level. Inspect D:\GameDevelopment\BuildLogs for actual outcomes. Fix the first observed failure before packaging. The editor steps have never run successfully here.

The native Content folder is empty. Configure DA_Roster with licensed skeletal meshes and compatible animation Blueprints for Rama and Lakshmana. Build /Game/Dharma/Maps/L_Ayodhya with real palace and garden assets. Place a player start and six tagged actors from PDRoyalEducation.cpp. Assign Ayodhya.Lakshmana to the companion, initially holding position. Verify the introductory sequence, all six interactions, save restoration and scene transitions in the editor before a Windows release.

Do not run the legacy route generator on production maps. It creates diagnostic geometry at campaign paths. No native build, screenshots or shipping executable exist at this checkpoint.

Browser commit 44cd717 passed 19 unit tests and two production Playwright tests. It is deployed separately on Vercel.
