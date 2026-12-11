# PROJECT DHARMA — Production Roadmap

## Product definition

A premium, original, third-person Indian mythological fantasy action-adventure RPG for Windows PC. The intended experience emphasizes cinematic presentation, responsive weapon combat, boss encounters, character relationships, exploration, traversal, and meaningful protagonist progression.

Broad inspiration may be drawn from the cinematic action-adventure genre, including God of War Ragnarök, but all characters, story, world, art, animation, music, and implementation must be original or properly licensed.

## Non-negotiable design constraints

- No puzzles anywhere in the game. Do not add puzzle rooms, puzzle gates, switches, symbol matching, logic puzzles, or puzzle-based traversal/progression.
- Do not treat the Next.js/Three.js browser prototype as the native Unreal game.
- The user-provided five-character lineup is the visual direction reference, not a substitute for 3D assets.
- Build real characters with skeletal meshes, rigs, materials, animation sets, facial presentation, and gameplay integration.
- Mouse and keyboard are first-class controls. Mouse controls camera/aim; weapon actions are contextual and remappable.
- The player grows stronger over time through new movesets, abilities, weapon mastery, equipment, and attributes. Avoid only inflating numerical stats or scaling every enemy to player level.
- Use original/licensed assets and maintain asset provenance/credits.

## Core cast

- The Warrior — Bearer of Dharma; playable protagonist.
- The Sage — Keeper of Wisdom; mentor with independent motivations.
- The Princess — Light of Hope; royal character with agency and consequential decisions.
- The Mystic — Seeker of Truth; morally complex supernatural character.
- The Vanara — Strength of Devotion; original vanara-inspired warrior ally.

## Campaign structure

1. The Forgotten Forest — establish protagonist, combat, first weapon, first companion, first major boss.
2. The Temple of Knowledge — reveal the world's history, introduce advanced enemies and abilities.
3. The Trial of Courage — mountain region, elite encounters, traversal, multi-phase boss.
4. The Kingdom of Choices — political conflict, relationships, side quests, branching outcomes.
5. The Path of Dharma — endgame region, final mastery, final boss, ending and credits.

Each chapter must contain authored missions, meaningful combat encounters, enemy variety, exploration, character moments, rewards, and a chapter conclusion. No chapter may rely on puzzles to gate progression.

## Gameplay pillars

### Player and camera
- Third-person over-the-shoulder camera, camera collision, sensitivity settings, lock-on, camera-relative movement, aim mode.
- Movement, sprint, jump, dodge, contextual traversal, interaction.
- Keyboard/mouse remapping and persisted settings.

### Combat
- Light/heavy attacks, combos, charged attacks, block, parry, dodge, stagger/poise, finishers, weapon switching, ranged aiming and projectile behavior.
- Animation-driven hit windows and readable startup/active/recovery frames.
- Responsive buffering without unlimited animation cancellation.
- Distinct weapon identities and movesets.

### Progression
- XP, levels, attributes, skill branches, active/passive abilities, weapon mastery, weapon/armor upgrades.
- Each chapter unlocks meaningful tactical options and new combat expression.
- Early enemies become more manageable as the protagonist grows; later enemies add new behaviors rather than simply scaling health.

### Enemies and bosses
- Distinct archetypes, readable telegraphs, patrol/detection/pursuit, flanking, defense, attack selection, reactions, stagger, death.
- Major bosses have unique identity, arenas, phases, attack patterns, vulnerability windows, transitions, rewards, and narrative purpose.

### Narrative and companions
- Original story, cinematic opening, chapter transitions, dialogue, companion interactions, boss introductions, final cinematic and credits.
- Dharma/Adharma choices affect relationships, quests, allies, and outcomes without reducing morality to a simplistic meter.

### World
- Interconnected authored regions, environmental storytelling, secrets, optional combat encounters, side quests, shortcuts, and traversal.
- Exploration is not puzzle solving.

## Production phases and exit criteria

### Phase 0 — Build gate
- Resolve Windows Application Control block through approved security workflow.
- Compile Unreal Editor target.
- Fix UHT and compiler errors.
- Launch project in editor.
- Exit only after a successful editor launch and recorded logs.

### Phase 1 — Vertical slice foundation
- Playable Warrior with a real rigged/animated character.
- Camera, movement, input, one fully usable weapon.
- Light/heavy attacks, dodge, block, parry, stamina, lock-on.
- One enemy archetype with functional AI.
- One boss with at least two readable phases.
- XP/upgrade loop and persistent save/load.
- One explorable Forgotten Forest level.
- No puzzle content.
- Exit only after in-editor and packaged build testing.

### Phase 2 — Chapter 1 production
- Complete authored mission flow, side content, NPC interactions, boss, rewards, cinematics, audio, and chapter conclusion.
- Art/animation/audio quality pass and QA.

### Phase 3 — Chapters 2–3
- Reuse robust systems, not placeholder encounters.
- Introduce new regions, enemy families, weapons/abilities, and boss mechanics.

### Phase 4 — Chapters 4–5
- Branching narrative outcomes, companion arcs, endgame progression, final boss, ending and credits.

### Phase 5 — Polish and release candidate
- Full regression testing, save migration, input remapping, accessibility/settings, performance profiling, packaging, clean-machine launch test, known-issues report.

## Quality gates

A feature is:
- NOT STARTED until work begins.
- IN PROGRESS while being built.
- IMPLEMENTED when code/content exists.
- TESTED only after the relevant test passes.
- BLOCKED when a dependency prevents progress.

Never claim a build, test, asset integration, or feature is complete without evidence. Keep build logs, test results, asset credits, and known issues current.

## Current hard blocker

Project records state that UnrealBuildTool is blocked by Windows Application Control (0x800711C7) when loading the generated module-rules assembly. Resolve this through the machine owner's approved security workflow. Do not bypass or weaken security controls. Until resolved, native Unreal changes cannot be honestly called compiled or runtime-tested.
