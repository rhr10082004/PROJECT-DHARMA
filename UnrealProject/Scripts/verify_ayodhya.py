"""Run inside a fresh editor process after bootstrap. Reads assets without saving levels."""
import unreal as ue


def verify():
    library = ue.EditorAssetLibrary
    levels = ue.get_editor_subsystem(ue.LevelEditorSubsystem)
    actors = ue.get_editor_subsystem(ue.EditorActorSubsystem)
    failures = []
    for path in ("/Game/Dharma/UI/T_OriginalRamayanaPoster", "/Game/Dharma/Audio/SW_SarayuAtDawn",
                 "/Game/Dharma/Surfaces/M_sandstone_blocks_05"):
        if not library.does_asset_exist(path):
            failures.append("Missing " + path)
    roster = library.load_asset("/Game/Dharma/Characters/DA_Roster")
    members = roster.get_editor_property("members") if roster else []
    for identity in (ue.PDCharacterIdentity.RAMA, ue.PDCharacterIdentity.LAKSHMANA):
        matches = [m for m in members if m.get_editor_property("identity") == identity
                   and (m.get_editor_property("all_stages") or
                        m.get_editor_property("stage") == ue.RamaAppearanceStage.ROYAL_TRAINING)]
        if not any(m.get_editor_property("body") and m.get_editor_property("animation") for m in matches):
            failures.append(f"No royal training rig and animation for {identity}")
    path = "/Game/Dharma/Maps/L_Ayodhya"
    if not library.does_asset_exist(path) or not levels.load_level(path):
        failures.append("Missing or unreadable " + path)
    else:
        world = actors.get_all_level_actors()
        if not any(isinstance(a, ue.PlayerStart) for a in world):
            failures.append("Missing player start")
        if not any(isinstance(a, ue.PDCompanionCharacter) and
                   a.get_editor_property("companion_identity") == ue.PDCharacterIdentity.LAKSHMANA and
                   "Ayodhya.Lakshmana" in [str(t) for t in a.get_editor_property("tags")] for a in world):
            failures.append("Missing Lakshmana companion at the training court")
        tags = [str(t) for a in world for t in a.get_editor_property("tags")]
        if "Route1" in tags:
            failures.append("Walkthrough level cannot be used for production")
        for name in ("Vashishtha", "Lakshmana", "Lotus", "Vishwamitra", "Kausalya", "ForestGate"):
            tag = "Ayodhya." + name
            if tags.count(tag) != 1:
                failures.append(f"Expected exactly one {tag} actor")
    if failures:
        raise RuntimeError("\n".join(failures))
    ue.log("PD_AYODHYA_CONTENT_PRESENT")


if __name__ == "__main__":
    verify()
