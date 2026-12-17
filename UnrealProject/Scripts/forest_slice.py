"""Offline terrain checks and editor assembly for The Silent Grove."""
import json
import math
import struct

from fetch_forest import ROOT

LEVEL = "/Game/Dharma/Maps/L_DandakaForest"
CAST = "/Game/Dharma/Characters/"
SPAWNS = {"Start": (15, -160), "Lakshmana": (13, -161), "Tataka": (0, 70)}


def plan(root=ROOT):
    terrain = root / "terrain"
    layout = json.loads((terrain / "layout.json").read_bytes())
    heights = struct.unpack("<255025H", (terrain / "TatakaGrove.r16").read_bytes())
    props = layout["props"]
    clues = [i for i, p in enumerate(props) if p["model"] == "dead_tree_trunk"
             and (p["x"], p["y"]) == (-11, -97)]
    if len(clues) != 1:
        raise ValueError("Expected one fallen trunk on the southern path")

    def height(x, y):
        return (heights[(y+252)*505+x+252]-32768)*100/512

    locations = {}
    for name, (x, y) in SPAWNS.items():
        z = height(x, y)
        if any(abs(height(x+dx, y+dy)-z) > 45 for dx, dy in ((1,0),(-1,0),(0,1),(0,-1))):
            raise ValueError("Steep spawn at " + name)
        if min(math.hypot(x-p["x"], y-p["y"]) for p in props) < (10 if name == "Tataka" else 2):
            raise ValueError("Obstructed spawn at " + name)
        if min(math.hypot(x-r[0], y-r[1]) for r in layout["river"]) < 10:
            raise ValueError("River too close to " + name)
        locations[name] = (100*x, 100*y, round(z, 2))
    return "Grove_%04d" % clues[0], locations


def verify(ue, scene):
    for tag, kind in (("Grove.Tree", ue.StaticMeshActor), ("Grove.Tataka", ue.PDTataka),
                      ("Grove.Lakshmana", ue.PDCompanionCharacter)):
        matches = [a for a in scene if ue.Name(tag) in a.get_editor_property("tags")]
        if len(matches) != 1 or not isinstance(matches[0], kind):
            raise RuntimeError("Review actor for " + tag + " in " + LEVEL)
    if sum(isinstance(a, ue.PlayerStart) for a in scene) != 1:
        raise RuntimeError("Expected one PlayerStart")
    if not any(isinstance(a, ue.NavMeshBoundsVolume) for a in scene):
        raise RuntimeError("Missing navigation bounds")


def assemble(ue, template):
    clue, locations = plan()
    assets = ue.EditorAssetLibrary
    levels = ue.get_editor_subsystem(ue.LevelEditorSubsystem)
    actors = ue.get_editor_subsystem(ue.EditorActorSubsystem)
    roster = assets.load_asset(CAST+"DA_Roster")
    stage = ue.RamaAppearanceStage.YOUNG_PRINCE
    for identity in (ue.PDCharacterIdentity.RAMA, ue.PDCharacterIdentity.LAKSHMANA):
        members = [m for m in roster.get_editor_property("members")
                   if m.get_editor_property("identity") == identity] if roster else []
        match = next((m for m in members if not m.get_editor_property("all_stages")
                      and m.get_editor_property("stage") == stage), None)
        if match is None:
            match = next((m for m in reversed(members) if m.get_editor_property("all_stages")), None)
        if not match or not all(match.get_editor_property(k) for k in ("body", "animation")):
            ue.log_warning("Forest needs body and animation for " + str(identity))
            return False
    if assets.does_asset_exist(LEVEL):
        if not levels.load_level(LEVEL):
            raise RuntimeError(LEVEL)
        verify(ue, actors.get_all_level_actors())
        return True

    path = CAST+"BP_Tataka"
    boss = assets.load_blueprint_class(path) if assets.does_asset_exist(path) else None
    default = ue.get_default_object(boss) if boss else None
    if not isinstance(default, ue.PDTataka) or not default.mesh.get_skeletal_mesh_asset() or not default.mesh.get_editor_property("anim_class"):
        ue.log_warning("Configure skeletal mesh and animation on " + path)
        return False
    if not levels.new_level_from_template(LEVEL, template):
        raise RuntimeError("Could not copy " + template)

    def tag(actor, name):
        actor.set_editor_property("tags", list(actor.get_editor_property("tags"))+[ue.Name("Grove."+name)])

    tree, = [a for a in actors.get_all_level_actors() if a.get_actor_label() == clue]
    tag(tree, "Tree")
    spawn = actors.spawn_actor_from_class
    for name, kind in (("Start", ue.PlayerStart), ("Lakshmana", ue.PDCompanionCharacter), ("Tataka", boss)):
        x, y, z = locations[name]
        capsule = ue.get_default_object(kind).get_component_by_class(ue.CapsuleComponent)
        pos = ue.Vector(x, y, z+capsule.get_scaled_capsule_half_height()+6)
        actor = spawn(kind, pos, ue.Rotator(yaw=-90 if name == "Tataka" else 90))
        if name == "Lakshmana":
            actor.set_editor_property("appearance_stage", stage)
        if name != "Start":
            tag(actor, name)
    bounds = spawn(ue.NavMeshBoundsVolume, ue.Vector(0,-4500,0))
    bounds.set_actor_scale3d(ue.Vector(95,150,30))
    verify(ue, actors.get_all_level_actors())
    if not levels.save_current_level():
        raise RuntimeError("Failed to save " + LEVEL)
    return True


if __name__ == "__main__":
    print("Forest terrain and spawn checks passed", plan())
