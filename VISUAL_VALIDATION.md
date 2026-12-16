# Visual Validation — PROJECT DHARMA (RAMAYANA)

## 2026-12-16

Unreal could not launch. No native screenshots or comparisons are claimed. The seven supplied source images matched their SHA-256 manifest. The Rejected folder now contains the earlier browser arrival and gameplay captures from before the palace revision. These are negative references only. The standalone character sheets and dedicated Kishkindha, Lanka and Rama Setu images remain missing.

Evidence directory: `UnrealProject/Saved/VisualValidation/`

## Visual Target Checklist (DesignReferences)

| Target | Reference Image | Unreal Map | Capture Status | Notes |
|---|---|---|---|---|
| Startup Screen (Original Poster) | `DesignReferences/Startup/REF_01_Original_Ramayana_Poster.png` | Startup UI | `NOT STARTED` | `UPDStartupWidget` C++ base & import script ready; blocked on UBT compilation (`0x800711C7`) |
| Chapter 1 — Ayodhya Palace & Market | `DesignReferences/Environments/REF_02_Ayodhya.png`, `REF_07_Ayodhya_Visual_Quality_Target.png` | `/Game/Dharma/Maps/L_Ayodhya` | `NOT STARTED` | Level & 3D assets require Editor launch after UBT unblock |
| Chapter 2/4/5 — Dense Forest & Stream | `DesignReferences/Environments/REF_03_Forest_Exploration.png`, `Gameplay/AdditionalGameplay/REF_06_Forest_Visual_Quality_Target.png` | `/Game/Dharma/Maps/L_DandakaForest` | `NOT STARTED` | Requires Nanite/Lumen terrain, trees, water & MetaHuman Rama/Lakshmana |
| Chapter 7 — Hanuman Boss Combat | `DesignReferences/Gameplay/REF_07_Hanuman_Boss_Combat.png` | `/Game/Dharma/Maps/L_LankaInfiltration` | `NOT STARTED` | Requires custom Vanara groom/rig, golden gada, multi-armed Rakshasa rig |
| Chapter 9 — Lanka Archery & Battlefield | `DesignReferences/Gameplay/REF_08_Lanka_Archery_Combat.png` | `/Game/Dharma/Maps/L_LankaWar` | `NOT STARTED` | Requires Lanka citadel, Niagara celestial arrow VFX, massed army formations |

No generated concept image is recorded as gameplay proof. Actual gameplay screenshots will be saved to `UnrealProject/Saved/VisualValidation/` once the native editor builds and launches.
