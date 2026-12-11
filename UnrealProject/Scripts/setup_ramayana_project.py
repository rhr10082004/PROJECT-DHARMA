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


def import_startup_poster() -> None:
    ensure_folder("/Game/Dharma/UI")
    if not os.path.exists(POSTER_PATH):
        unreal.log_warning(f"Startup poster missing at {POSTER_PATH}")
        return

    task = unreal.AssetImportTask()
    task.filename = POSTER_PATH
    task.destination_path = "/Game/Dharma/UI"
    task.destination_name = "T_OriginalRamayanaPoster"
    task.automated = True
    task.save = True
    task.replace_existing = True
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    unreal.log("Imported T_OriginalRamayanaPoster to /Game/Dharma/UI")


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
        asset = asset_tools.create_asset(asset_name, pkg_path, unreal.PDChapterData, unreal.DataAssetFactory())
        if asset:
            asset.set_editor_property("ChapterNumber", num)
            asset.set_editor_property("DisplayName", display_name)
            asset.set_editor_property("RegionName", region)
            unreal.EditorAssetLibrary.save_loaded_asset(asset)


def main() -> None:
    import_startup_poster()
    create_chapter_data_assets()
    unreal.log("RAMAYANA Unreal Python asset bootstrap complete.")


if __name__ == "__main__":
    main()
