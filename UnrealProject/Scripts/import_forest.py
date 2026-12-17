"""UE 5.9 editor only. Generate a separate art review map from verified source files."""
import json
import sys
from pathlib import Path
import unreal as ue

sys.path.insert(0, str(Path(__file__).parent))
from forest_slice import assemble
from fetch_forest import ROOT, MODELS, GROUND
from setup_ramayana_project import import_source, ensure_folder

BASE = "/Game/Dharma/Forest"
MAP = BASE + "/L_TatakaTerrain"
assets = ue.EditorAssetLibrary
tools = ue.AssetToolsHelpers.get_asset_tools()


def floor_material():
    name = "M_TatakaFloor"
    path = BASE + "/" + name
    if assets.does_asset_exist(path):
        return assets.load_asset(path)
    lib = ue.MaterialEditingLibrary
    mp = ue.MaterialProperty
    sampler = ue.MaterialSamplerType
    compression = ue.TextureCompressionSettings
    mat = tools.create_asset(name, BASE, ue.Material, ue.MaterialFactoryNew())
    uv = lib.create_material_expression(mat, ue.MaterialExpressionTextureCoordinate, -900, 0)
    for axis in ("u_tiling", "v_tiling"):
        uv.set_editor_property(axis, .33)
    for index, (key, kind, mode, pins) in enumerate([
        ("Diffuse", None, sampler.SAMPLERTYPE_COLOR, {"RGB": mp.MP_BASE_COLOR}),
        ("nor_dx", compression.TC_NORMALMAP, sampler.SAMPLERTYPE_NORMAL, {"RGB": mp.MP_NORMAL}),
        ("arm", compression.TC_MASKS, sampler.SAMPLERTYPE_MASKS,
         {"R": mp.MP_AMBIENT_OCCLUSION, "G": mp.MP_ROUGHNESS, "B": mp.MP_METALLIC}),
    ]):
        tex = import_source(str(ROOT / GROUND / (key + ".jpg")), BASE, "T_Grove_" + key)
        if kind is not None:
            tex.set_editor_property("compression_settings", kind)
            tex.set_editor_property("srgb", False)
            if not assets.save_loaded_asset(tex, False):
                raise RuntimeError(key)
        node = lib.create_material_expression(mat, ue.MaterialExpressionTextureSample, -500, 280*index)
        node.set_editor_property("texture", tex)
        node.set_editor_property("sampler_type", mode)
        if not lib.connect_material_expressions(uv, "", node, "UVs"):
            raise RuntimeError("Missing UV connection")
        for channel, output in pins.items():
            if not lib.connect_material_property(node, channel, output):
                raise RuntimeError(key + channel)
    lib.recompile_material(mat)
    if not assets.save_loaded_asset(mat, False):
        raise RuntimeError(path)
    return mat


def meshes(name):
    folder = BASE + "/" + name
    ensure_folder(folder)
    if not assets.list_assets(folder):
        task = ue.AssetImportTask()
        task.filename = str(ROOT / name / (name + ".gltf"))
        task.destination_path = folder
        task.automated = task.save = True
        task.replace_existing = False
        tools.import_asset_tasks([task])
    items = [assets.load_asset(p) for p in sorted(assets.list_assets(folder))]
    result = [m for m in items if isinstance(m, ue.StaticMesh)]
    if not result:
        raise RuntimeError("No static meshes imported in " + folder)
    return result


def import_arrow():
    folder = BASE + "/Archery"
    path = folder + "/SM_RoyalArrow"
    ensure_folder(folder)
    if not assets.does_asset_exist(path):
        task = ue.AssetImportTask()
        task.filename = str(ROOT / "SM_RoyalArrow.glb")
        task.destination_path = folder
        task.automated = task.save = True
        task.replace_existing = False
        tools.import_asset_tasks([task])
        if not assets.does_asset_exist(path):
            items = [assets.load_asset(item) for item in assets.list_assets(folder)]
            models = [item for item in items if isinstance(item, ue.StaticMesh)]
            if len(models) != 1 or not assets.rename_loaded_asset(models[0], path):
                raise RuntimeError("Cannot locate the single arrow mesh")
    mesh = assets.load_asset(path)
    if not isinstance(mesh, ue.StaticMesh):
        raise RuntimeError("Invalid arrow mesh")
    bounds = mesh.get_bounding_box()
    delta = bounds.max - bounds.min
    if abs((delta.x**2 + delta.y**2 + delta.z**2)**.5 - 82) > 1:
        raise RuntimeError("Arrow imported with unexpected scale")


def build():
    import_arrow()
    for name in ("Canopy","River","Sweep","Stonefall","DustVeil","Echo","Impact"):
        sound = import_source(str(ROOT / "audio" / (name+".wav")), BASE+"/Audio", "SW_"+name)
        if not isinstance(sound, ue.SoundWave):
            raise RuntimeError(name)
        sound.set_editor_property("looping", name in ("Canopy","River"))
        if not assets.save_loaded_asset(sound, False):
            raise RuntimeError("Cannot save " + name)
    layout = json.loads((ROOT / "terrain/layout.json").read_bytes())
    levels = ue.get_editor_subsystem(ue.LevelEditorSubsystem)
    actors = ue.get_editor_subsystem(ue.EditorActorSubsystem)
    landscapes = ue.get_editor_subsystem(ue.LandscapeEditorSubsystem)
    ensure_folder(BASE)
    if assets.does_asset_exist(MAP):
        if not levels.load_level(MAP):
            raise RuntimeError(MAP)
    else:
        groups = {name: meshes(name) for name in MODELS}
        material = floor_material()
        if not levels.new_level(MAP):
            raise RuntimeError(MAP)
        terrain = landscapes.create_landscape(ue.Vector(), ue.Rotator(), ue.Vector(100,100,25),
                                              ue.IntPoint(8,8), 1, 63, material)
        terrain.create_edit_layer("ForestTerrain")
        landscapes.import_heightmap_from_file(terrain, "ForestTerrain", str(ROOT / "terrain/TatakaGrove.r16"))
        for i, prop in enumerate(layout["props"]):
            group = groups[prop["model"]]
            location = ue.Vector(*(100*prop[k] for k in ("x","y","z")))
            item = actors.spawn_actor_from_object(group[i % len(group)], location, ue.Rotator(yaw=prop["yaw"]))
            item.set_actor_scale3d(ue.Vector(*([prop["scale"]]*3)))
            item.set_actor_label("Grove_%04d" % i)
        spawn = actors.spawn_actor_from_class
        water = [ue.Vector(*(v*100 for v in point)) for point in layout["river"]]
        river = spawn(ue.WaterBodyRiver, water[0])
        river.get_water_spline().set_spline_points(water, ue.SplineCoordinateSpace.WORLD, True)
        sky = ue.Vector(0,0,6000)
        spawn(ue.SkyAtmosphere, sky)
        sun = spawn(ue.DirectionalLight, sky, ue.Rotator(pitch=-32, yaw=-65))
        sun.get_component_by_class(ue.DirectionalLightComponent).set_editor_property("atmosphere_sun_light", True)
        light = spawn(ue.SkyLight, sky).get_component_by_class(ue.SkyLightComponent)
        light.set_mobility(ue.ComponentMobility.MOVABLE)
        light.set_editor_property("real_time_capture", True)
        fog = spawn(ue.ExponentialHeightFog, ue.Vector()).get_component_by_class(ue.ExponentialHeightFogComponent)
        fog.set_editor_property("enable_volumetric_fog", True)
        if not levels.save_current_level():
            raise RuntimeError("Level save failed")
    scene = actors.get_all_level_actors()
    land = next(a for a in scene if isinstance(a, ue.Landscape))
    res = landscapes.get_landscape_resolution(land)
    count = sum(a.get_actor_label().startswith("Grove_") for a in scene)
    if (res.x,res.y) != (505,505) or count != len(layout["props"]):
        raise RuntimeError("Review existing terrain and placement count. Preserved " + MAP)
    river = next(a for a in scene if isinstance(a, ue.WaterBodyRiver))
    if river.get_water_spline().get_number_of_spline_points() != len(layout["river"]):
        raise RuntimeError("Incomplete river")
    ue.log("PD_FOREST_STAGING_PRESENT")
    if assemble(ue, MAP):
        ue.log("PD_FOREST_ACTORS_PRESENT")
    else:
        ue.log_warning("PD_FOREST_CAST_INCOMPLETE")


if __name__ == "__main__":
    build()
