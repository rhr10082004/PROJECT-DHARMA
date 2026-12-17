"""Offline checks for the exact art revision and the generated grove."""
from pathlib import Path
import hashlib
import json
import math
import struct
from fetch_forest import ROOT, GROUND, MODELS


def require(ok, detail):
    if not ok:
        raise ValueError(detail)


def check():
    manifest = json.loads(Path(__file__).with_name("forest_sources.json").read_bytes())
    require(set(manifest) == {GROUND, *MODELS}, "Unexpected asset list")
    total = meshes = triangles = 0
    for name, records in manifest.items():
        for relative, digest in records.items():
            path = ROOT / name / relative
            require(hashlib.sha256(path.read_bytes()).hexdigest() == digest, path)
            total += path.stat().st_size
        if name == GROUND:
            continue
        scene = json.loads((ROOT / name / (name + ".gltf")).read_bytes())
        for ref in scene["images"] + scene["buffers"]:
            require(ref["uri"] in records, ref)
        meshes += len(scene["meshes"])
        for mesh in scene["meshes"]:
            for part in mesh["primitives"]:
                require(part.get("mode", 4) == 4, name)
                triangles += scene["accessors"][part["indices"]]["count"] // 3
    folder = ROOT / "terrain"
    heights = struct.unpack("<255025H", (folder / "TatakaGrove.r16").read_bytes())
    masks = [(folder / (n+".r8")).read_bytes() for n in ("Trail","Cliff","Riverbed","LeafLitter")]
    require(all(len(m)==len(heights) for m in masks), "Mask size")
    require(all(abs(sum(v)-255)<=1 for v in zip(*masks)), "Layer weights")
    data = json.loads((folder / "layout.json").read_bytes())
    require({p["model"] for p in data["props"]} == set(MODELS), "Missing model")
    for p in data["props"]:
        x,y = p["x"],p["y"]
        z = (heights[(y+252)*505+x+252]-32768)/512
        require(abs(p["z"]-z)<.13 and math.hypot(x,y-70)>=25, p)
        require(abs(x-12*math.sin(y/29)-7*math.sin(y/14))>2, p)
    river = data["river"]
    require(len(river)==85 and all(a[2]>b[2] for a,b in zip(river,river[1:])), "River slope")
    print(total, "bytes verified,", meshes, "meshes,", triangles, "triangles,", len(data["props"]), "placements")


if __name__ == "__main__":
    check()
