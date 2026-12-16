"""
Unreal Editor Python Automation Script for RAMAYANA (PROJECT DHARMA).
Run inside Unreal Engine 5.9 Editor Python environment once ProjectDharmaEditor compiles:
    UnrealEditor-Cmd.exe ProjectDharma.uproject -ExecutePythonScript="Scripts/setup_ramayana_project.py"
"""

import os
import unreal


PROJECT_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
POSTER_PATH = os.path.join(PROJECT_ROOT, "DesignReferences", "Startup", "REF_01_Original_Ramayana_Poster.png")


def ensure_folder(asset_path: str) -> None:
    if not unreal.EditorAssetLibrary.does_directory_exist(asset_path):
        unreal.EditorAssetLibrary.make_directory(asset_path)


def import_source(source, folder, name):
    ensure_folder(folder)
    path = folder + "/" + name
    if not unreal.EditorAssetLibrary.does_asset_exist(path):
        if not os.path.isfile(source):
            raise FileNotFoundError(source)
        task = unreal.AssetImportTask()
        task.filename = source
        task.destination_path = folder
        task.destination_name = name
        task.automated = True
        task.save = True
        task.replace_existing = False
        unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    asset = unreal.EditorAssetLibrary.load_asset(path)
    if not asset:
        raise RuntimeError("Could not load " + path)
    return asset


def setup_front_end():
    poster = import_source(POSTER_PATH, "/Game/Dharma/UI", "T_OriginalRamayanaPoster")
    if not isinstance(poster, unreal.Texture2D):
        raise RuntimeError("Startup art must be a texture")
    source = os.path.abspath(os.path.join(PROJECT_ROOT, "..", "public", "assets", "sarayu-at-dawn.wav"))
    theme = import_source(source, "/Game/Dharma/Audio", "SW_SarayuAtDawn")
    if not isinstance(theme, unreal.SoundWave):
        raise RuntimeError("Score must be a sound wave")
    theme.set_editor_property("looping", True)
    if not unreal.EditorAssetLibrary.save_loaded_asset(theme, only_if_is_dirty=False):
        raise RuntimeError("Could not save menu music")


def setup_materials():
    sources = os.path.abspath(os.path.join(PROJECT_ROOT, "..", "public", "assets"))
    folder = "/Game/Dharma/Surfaces"
    library = unreal.MaterialEditingLibrary
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    for surface in ("sandstone_blocks_05", "forest_ground_04", "bark_brown_02", "rock_ground"):
        name = "M_" + surface
        if unreal.EditorAssetLibrary.does_asset_exist(folder + "/" + name):
            continue
        diffuse = import_source(os.path.join(sources, surface + "_Diffuse.jpg"), folder, "T_" + surface + "_D")
        normal = import_source(os.path.join(sources, surface + "_nor_gl.jpg"), folder, "T_" + surface + "_N")
        normal.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP)
        normal.set_editor_property("srgb", False)
        normal.set_editor_property("flip_green_channel", True)
        if not unreal.EditorAssetLibrary.save_loaded_asset(normal, only_if_is_dirty=False):
            raise RuntimeError("Cannot save normal map " + surface)
        material = tools.create_asset(name, folder, unreal.Material, unreal.MaterialFactoryNew())
        if not material:
            raise RuntimeError("Cannot create " + name)
        for texture, prop, sampler, y in (
            (diffuse, unreal.MaterialProperty.MP_BASE_COLOR, unreal.MaterialSamplerType.SAMPLERTYPE_COLOR, -250),
            (normal, unreal.MaterialProperty.MP_NORMAL, unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL, 200),
        ):
            node = library.create_material_expression(material, unreal.MaterialExpressionTextureSample, -450, y)
            node.set_editor_property("texture", texture)
            node.set_editor_property("sampler_type", sampler)
            if not library.connect_material_property(node, "RGB", prop):
                raise RuntimeError("Texture connection failed for " + name)
        roughness = library.create_material_expression(material, unreal.MaterialExpressionConstant, -270, 70)
        roughness.set_editor_property("r", 0.65 if surface == "sandstone_blocks_05" else 0.86)
        if not library.connect_material_property(roughness, "", unreal.MaterialProperty.MP_ROUGHNESS):
            raise RuntimeError("Roughness connection failed for " + name)
        library.recompile_material(material)
        if not unreal.EditorAssetLibrary.save_loaded_asset(material, only_if_is_dirty=False):
            raise RuntimeError("Material save failed for " + name)


def ensure_roster():
    folder = "/Game/Dharma/Characters"
    ensure_folder(folder)
    if unreal.EditorAssetLibrary.does_asset_exist(folder + "/DA_Roster"):
        return
    factory = unreal.DataAssetFactory()
    factory.set_editor_property("data_asset_class", unreal.PDCharacterRoster.static_class())
    roster = unreal.AssetToolsHelpers.get_asset_tools().create_asset(
        "DA_Roster", folder, unreal.PDCharacterRoster, factory)
    if not roster or not unreal.EditorAssetLibrary.save_loaded_asset(roster, only_if_is_dirty=False):
        raise RuntimeError("Cannot save character roster")
    unreal.log_warning("Empty character roster created. Licensed rigs are still required.")


def create_chapter_data_assets() -> None:
    ensure_folder("/Game/Dharma/Data/Chapters")
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    chapters = [
        (1, "BirthOfRama", "The Birth of Rama", "Ayodhya"),
        (2, "WarriorsJourney", "The Warrior's Journey", "Sacred Forests"),
        (3, "Swayamvara", "The Swayamvara", "Mithila"),
        (4, "FourteenYearExile", "The Fourteen-Year Exile", "Ayodhya to Panchavati"),
        (5, "AbductionOfSita", "The Abduction of Sita", "Panchavati and Southern Wilderness"),
        (6, "AllianceOfKishkindha", "The Alliance of Kishkindha", "Kishkindha"),
        (7, "SearchForSita", "The Search for Sita", "Southern Coast and Lanka"),
        (8, "BridgeToLanka", "The Bridge to Lanka", "Southern Coast"),
        (9, "GreatWarOfLanka", "The Great War of Lanka", "Lanka"),
        (10, "ReturnOfRama", "The Return of Rama", "Ayodhya and Valmiki's Hermitage"),
    ]
    for num, code_name, display_name, region in chapters:
        pkg_path = "/Game/Dharma/Data/Chapters"
        asset_name = f"DA_Chapter_{num:02d}_{code_name}"
        full_path = f"{pkg_path}/{asset_name}"
        if unreal.EditorAssetLibrary.does_asset_exist(full_path):
            continue
        factory = unreal.DataAssetFactory()
        factory.set_editor_property("data_asset_class", unreal.PDChapterData.static_class())
        asset = asset_tools.create_asset(asset_name, pkg_path, unreal.PDChapterData, factory)
        if not asset:
            raise RuntimeError("Could not create " + full_path)
        asset.set_editor_property("chapter_number", num)
        asset.set_editor_property("display_name", display_name)
        asset.set_editor_property("region_name", region)
        if not unreal.EditorAssetLibrary.save_loaded_asset(asset):
            raise RuntimeError("Could not save " + full_path)


def main() -> None:
    setup_front_end()
    ensure_roster()
    setup_materials()
    create_chapter_data_assets()
    unreal.log("RAMAYANA Unreal Python asset bootstrap complete.")


if __name__ == "__main__":
    main()
