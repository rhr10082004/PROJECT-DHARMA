"""Run in a fresh Unreal Editor session with -ExecutePythonScript. Never replaces maps."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def routes():
    source = Path(__file__).with_name("routes.js").read_text(encoding="utf-8")
    return json.loads(source.split("=", 1)[1].strip().rstrip(";"))


def layout(route):
    _, _, theme, names, offsets = route
    width = 600 if theme == "bridge" else 3200
    yield "Cube", "Ground", (2000, 0, -50), (5000, width, 100)
    for sign in (-1, 1):
        yield "Cube", "Edge", (2000, sign * (width / 2 - 25), 60), (5000, 50, 120)
    for x in (-475, 4475):
        yield "Cube", "Edge", (x, 0, 60), (50, width, 120)
    for i, (name, offset) in enumerate(zip(names, offsets), 1):
        x, y = i * 1250, offset * 400
        yield "Cylinder", f"Route{i}", (x, y, 5), (330, 330, 10)
        for sign in (-1, 1):
            side = sign * (width / 2 - 155)
            if theme == "forest":
                for dx in (-350, 0, 350):
                    yield "Cylinder", "Trunk", (x + dx, side, 175), (65, 65, 350)
                    yield "Sphere", "Crown", (x + dx, side, 450), (310, 310, 340)
            elif theme == "ridge":
                yield "Sphere", "Ridge", (x, side, 0), (1100, 650, 800 + 230 * i)
            elif theme == "bridge":
                yield "Cylinder", "Post", (x, sign * 270, 130), (60, 60, 260)
            else:
                size = 340 if theme == "fort" else 125
                yield "Cylinder", "Pillar", (x, side, 350), (size, size, 700)
        if theme in ("palace", "fort"):
            yield "Cube", "Lintel", (x, 0, 725), (250, width, 50)


def build():
    import unreal as ue
    levels = ue.get_editor_subsystem(ue.LevelEditorSubsystem)
    actors = ue.get_editor_subsystem(ue.EditorActorSubsystem)
    library = ue.EditorAssetLibrary
    folder = "/Game/Dharma/Maps"
    if not library.does_directory_exist(folder):
        library.make_directory(folder)
    meshes = {kind: ue.load_asset("/Engine/BasicShapes/" + kind)
              for kind in ("Cube", "Cylinder", "Sphere")}
    if not all(meshes.values()):
        raise RuntimeError("Engine basic shapes unavailable")
    for route in routes():
        path = folder + "/" + route[0]
        if library.does_asset_exist(path) or (ROOT / "Content/Dharma/Maps" / (route[0] + ".umap")).exists():
            ue.log_warning("Existing level skipped: " + path)
            continue
        if not levels.new_level(path):
            raise RuntimeError("Cannot create " + path)
        actors.spawn_actor_from_class(ue.PlayerStart, ue.Vector(0, 0, 110))
        actors.spawn_actor_from_class(ue.DirectionalLight, ue.Vector(0, 0, 1200),
                                      ue.Rotator(pitch=-55, yaw=35, roll=0))
        actors.spawn_actor_from_class(ue.SkyAtmosphere, ue.Vector())
        for shape, label, pos, dims in layout(route):
            actor = actors.spawn_actor_from_object(meshes[shape], ue.Vector(*pos))
            actor.set_actor_scale3d(ue.Vector(*(v / 100 for v in dims)))
            actor.set_actor_label(label)
            if label.startswith("Route"):
                name = route[3][int(label[-1]) - 1]
                actor.set_editor_property("tags", [ue.Name(label), ue.Name(name)])
        if not levels.save_current_level():
            raise RuntimeError("Cannot save " + path)
        ue.log("Saved blockout " + path)

    # Check saved maps, including any skipped on a previous run, before launch.
    for key, _, _, names, _ in routes():
        path = folder + "/" + key
        if not levels.load_level(path):
            raise RuntimeError("Cannot reopen " + path)
        world = actors.get_all_level_actors()
        if not any(isinstance(a, ue.PlayerStart) for a in world):
            raise RuntimeError("Missing player start in " + path)
        tags = [[str(t) for t in a.get_editor_property("tags")] for a in world]
        for i, name in enumerate(names, 1):
            tag = f"Route{i}"
            if [row[:2] for row in tags if tag in row] != [[tag, name]]:
                raise RuntimeError(f"{path}: missing or inconsistent {tag}")
    ue.log("PD_ROUTES_READY")


if __name__ == "__main__":
    build()
