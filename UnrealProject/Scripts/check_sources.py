"""Offline checks only. Never counts as Unreal compilation or gameplay testing."""
import ast
import hashlib
from pathlib import Path
import re
import wave

PROJECT = Path(__file__).resolve().parents[1]
MODULE = PROJECT / "Source/ProjectDharma"
REFERENCES = PROJECT / "DesignReferences"
PUBLIC = PROJECT.parent / "public/assets"


def check(condition, message):
    if not condition:
        raise ValueError(message)


def main():
    for path in (PROJECT / "Scripts").glob("*.py"):
        ast.parse(path.read_text(encoding="utf-8-sig"), filename=str(path))
    records = (REFERENCES/"SHA256_MANIFEST.txt").read_text(encoding="utf-8-sig").splitlines()
    check(len(records) == 7, "Expected seven supplied references")
    for line in records:
        name, size, digest = line.split("|")
        data = (REFERENCES/name).read_bytes()
        check(len(data) == int(size) and hashlib.sha256(data).hexdigest() == digest.lower(), name)
    poster = (REFERENCES/"Startup/REF_01_Original_Ramayana_Poster.png").read_bytes()
    check(poster == (PUBLIC/"project-dharma-key-art.png").read_bytes(), "Different startup posters")
    check(poster == (REFERENCES/"REF_05_Original_Ramayana_Poster.png").read_bytes(), "Poster drift")
    for name in ("live", "liveintro"):
        check(len(list((REFERENCES/"Rejected").glob("*_"+name+".jpg"))) == 1, name)
    with wave.open(str(PUBLIC/"sarayu-at-dawn.wav")) as score:
        check(score.getnchannels()==2 and score.getsampwidth()==2, "Score PCM format")
        check(score.getnframes()==32*score.getframerate(), "Score length")
        check(any(score.readframes(score.getnframes())), "Silent score")
    print("Seven reference hashes, original poster copies, two browser captures and 32 s stereo PCM verified")
    controls = (MODULE/"Private/PDDesktopInput.cpp").read_text()
    player = (MODULE/"Private/PDCharacter.cpp").read_text()
    bindings = re.findall(r'Map\(TEXT\("(\w+)"\), (.+?), EKeys::(\w+)', controls)
    keys = {name:key for name, _, key in bindings}
    check(len(keys)==len(bindings)==len(set(keys.values())), "Duplicate desktop binding")
    settings = (PROJECT/"Config/DefaultInput.ini").read_text()
    for action, key in re.findall(r'ActionName="(\w+)".*?Key=(\w+)',settings):
        if action not in ("TargetNext","TargetPrevious"):
            check(keys.get(action)==key, action)
    for name,key in dict(Forward="W",Back="S",Left="A",Right="D",Pitch="MouseY",Yaw="MouseX",
                         WeaponCycle="MouseWheelAxis",Confirm="Enter",Pause="Escape").items():
        check(keys.get(name)==key, name)
    for name, action, _ in bindings:
        field = action.replace("FindOrAdd","FindChecked")
        check("Enhanced->BindAction("+field in player, "No Enhanced Input handler for "+name)
    print(f"{len(keys)} unique desktop bindings matched source handlers")
    front = (MODULE/"Private/PDFrontEnd.cpp").read_text()
    importer = (PROJECT/"Scripts/setup_ramayana_project.py").read_text()
    for name in ("T_OriginalRamayanaPoster","SW_SarayuAtDawn"):
        check(name in importer and name in front, name)
    for label in ("ENTER GAME","New Game","Continue","Load Game","Chapter Selection","Settings","Controls","Credits","Exit Game"):
        check(f'TEXT("{label}")' in front, label)
    print("Startup asset names and menu labels matched source")
    for surface in ("sandstone_blocks_05","forest_ground_04","bark_brown_02","rock_ground"):
        for suffix in ("Diffuse","nor_gl"):
            data = (PUBLIC/f"{surface}_{suffix}.jpg").read_bytes()
            check(data.startswith(b"\xff\xd8") and data.endswith(b"\xff\xd9"), surface)
    print("Four pairs of surface source files present with JPEG signatures")
    scene = (MODULE/"Private/PDRoyalEducation.cpp").read_text()
    tags = re.findall(r'\{TEXT\("Ayodhya\.(\w+)"\), (true|false)',scene)
    content_check = (PROJECT/"Scripts/verify_ayodhya.py").read_text()
    check([name for name,_ in tags] == ["Vashishtha","Lakshmana","Lotus","Vishwamitra","Kausalya","ForestGate"],
          "Royal education sequence changed")
    check([name for name,hit in tags if hit=="true"]==["Lotus"],"Wrong lotus trial trigger")
    for name,_ in tags:
        check(f'"{name}"' in content_check, f"Missing level check for {name}")
    print("Six royal education tags matched the editor content check")


if __name__ == "__main__":
    main()
