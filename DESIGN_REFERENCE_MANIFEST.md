# RAMAYANA (PROJECT DHARMA) — Visual Reference Manifest

This manifest inventories all owner-supplied visual targets and maps them to the `UnrealProject/DesignReferences/` directory structure. All original files at `DesignReferences/` root and `public/assets/project-dharma-key-art.png` are preserved unchanged.

## Available Reference Images

| Original Filename | Destination Filename | SHA-256 (verified) | Description | Intended Chapter(s) | Character / Environment | Asset Requirements | Status |
|---|---|---|---|---|---|---|---|
| `REF_05_Original_Ramayana_Poster.png` (identical to `public/assets/project-dharma-key-art.png`) | `Startup/REF_01_Original_Ramayana_Poster.png` | `F3D2786E994FAB4CA8505651B479F949B6B1EBDBB18593F28239F4A84DAFFD6D` | Promotional key art showing Rama, Sita, Lakshmana, Hanuman, Ravana, Ayodhya, and Lanka | Startup / Title Screen | Principal Cast & Key Locations | High-res startup texture (`UTexture2D`), UMG startup widget integration | AVAILABLE |
| `REF_03_Ayodhya_Open_World.png` | `Environments/REF_02_Ayodhya.png` | `EC57480C9A96339625BDB41C86CD792D3C785867D6B8DDA75D12F22EF4CAC132` | Over-the-shoulder view of Rama approaching Ayodhya palace through bustling stone market street with citizens, merchants, guards, and cattle | Chapter 1, Chapter 4, Chapter 10 | Rama / Ayodhya City & Palace | Carved sandstone pillars, market stalls, fabrics, NPCs with routines, animals, sunlight & shadows | AVAILABLE |
| `REF_01_Forest_Exploration.png` | `Environments/REF_03_Forest_Exploration.png` | `07A449B37A76746FA7C9D58F013FA23A3E85A1797E9634A55F3ED69B357BB37B` | Over-the-shoulder view of Rama and Lakshmana walking beside a forest stream, waterfalls, banyan-like roots, mossy rocks, and wildlife | Chapter 2, Chapter 4, Chapter 5 | Rama, Lakshmana / Dandaka & Panchavati Forests | Photoreal trees with exposed roots, ferns, mossy rocks, flowing stream & waterfall shaders, deer wildlife | AVAILABLE |
| `REF_07_Ayodhya_Visual_Quality_Target.png` | `Environments/REF_07_Ayodhya_Visual_Quality_Target.png` | `EAF24B194FC83A02ACF4F8E19E5A48767836FFB4EC50836F12A21C43D39FF180` | Palace gardens and grand stone staircase approach with royal elephants, citizens under banyan tree, and classical Indian temple-palace architecture | Chapter 1, Chapter 3, Chapter 10 | Ayodhya Palace Gardens | Grand Nagara/classical stone palace architecture, ceremonial elephants, seated/conversing NPCs, dense gardens | AVAILABLE |
| `REF_02_Hanuman_Boss_Combat.png` | `Bosses/REF_07_Hanuman_Boss_Combat.png` | `2F7F5AECD344CECC12ABEEE2E70E8AC843D4A8B1F0B4D43FCCC3075ACEF94C18` | Over-the-shoulder view of Hanuman wielding golden gada facing a massive multi-armed Rakshasa commander inside golden-spired Lanka fortress | Chapter 7, Chapter 9 | Hanuman / Lanka Fortress & Boss Arena | Realistic Vanara anatomy & fur groom, golden gada, giant multi-armed boss rig, waterfalls, Lanka fortress walls | AVAILABLE |
| `REF_04_Lanka_Archery_Combat.png` | `Combat/REF_08_Lanka_Archery_Combat.png` | `863AB0945FE93B99EC6BCD54B1873F55EFD896E13A8E13ECE9F6E74C4578B6ED` | Over-the-shoulder archery combat with glowing celestial bow and arrow aiming across dusty battlefield toward golden Lanka citadel | Chapter 9 | Rama / Lanka Battlefield & Citadel | Ornate celestial bow, glowing arrow VFX (Niagara), war elephants, massed army formations, smoke/fire/dust | AVAILABLE |
| `REF_06_Forest_Visual_Quality_Target.png` | `Environments/REF_06_Forest_Visual_Quality_Target.png` | `A65472F205DA9D82793BEADCD83750AF8C5FC5D72FC88A250D987266338BE9AF` | Photoreal atmospheric forest trail quality benchmark with mossy boulders, gnarled roots, shrine fire, and misty backlight | Chapter 2, Chapter 4, Chapter 5 | Forest Exploration Benchmark | Megascans-grade rocky forest ground cover, volumetric mist, directional sun shafts | AVAILABLE |

## Additional references and missing images

| Intended Filename | Description | Intended Chapter(s) | Character / Environment | Status |
|---|---|---|---|---|
| `Characters/REF_Rama.png` | Dedicated standalone Rama character turnaround/sheet | All Rama chapters (1–6, 8–10) | Rama | MISSING (partial visual ref in `REF_05`, `REF_03`, `REF_01`, `REF_04`) |
| `Characters/REF_Sita.png` | Dedicated standalone Sita character sheet | Chapters 3–5, 7, 9–10 | Sita | MISSING (partial visual ref in `REF_05`) |
| `Characters/REF_Lakshmana.png` | Dedicated standalone Lakshmana character sheet | Chapters 1–6, 8–10 | Lakshmana | MISSING (partial visual ref in `REF_05`, `REF_01`) |
| `Characters/REF_Hanuman.png` | Dedicated standalone Hanuman character sheet | Chapters 6–10 | Hanuman | MISSING (partial visual ref in `REF_05`, `REF_02`) |
| `Characters/REF_Ravana.png` | Dedicated standalone Ravana character sheet | Chapters 5, 7, 9 | Ravana | MISSING (partial visual ref in `REF_05`) |
| `Environments/REF_04_Kishkindha.png` | Dedicated Kishkindha mountain/cave kingdom concept | Chapter 6 | Kishkindha | MISSING |
| `Environments/REF_05_Lanka.png` | Dedicated Lanka architectural concept | Chapters 7, 9 | Lanka | MISSING (partial visual ref in `REF_02`, `REF_04`, `REF_05`) |
| `Environments/REF_06_Rama_Setu.png` | Dedicated Rama Setu coastal bridge concept | Chapter 8 | Southern Coast & Rama Setu | MISSING |
| `RejectedPrototypes/REF_09_Browser_liveintro.jpg` | Pre-palace browser capture (liveintro) | Ayodhya | Negative reference only | AVAILABLE |
| `RejectedPrototypes/REF_10_Browser_live.jpg` | Pre-palace browser capture (live) | Ayodhya | Negative reference only | AVAILABLE |
| `Bosses/REF_Tataka.png` | Tataka poses, scale and attack silhouettes | Chapter 2 | Tataka | MISSING |
| `Bosses/REF_Ravana.png` | Final confrontation staging and phase silhouettes | Chapter 9 | Ravana | MISSING |
| `Cinematics/REF_Tataka_Encounter.png` | Shot board for arrival, encounter and aftermath | Chapter 2 | Rama, Lakshmana, Vishwamitra and Tataka | MISSING |

Negative references are excluded from production. The filenames in missing rows are proposed destinations. No benchmark footage or third-party game assets belong in Content.
