"""Resume verified CC0 forest downloads to D:, outside the game repository."""
import hashlib
import json
import os
import random
import time
from datetime import datetime, timezone
from email.utils import parsedate_to_datetime
from pathlib import Path, PurePosixPath
from urllib.parse import urlparse
from urllib.request import Request, urlopen
from urllib.error import HTTPError, URLError

ROOT = Path(os.getenv("PD_FOREST_SOURCE","D:/GameDevelopment/AssetLibrary/Forest"))
MODELS = ("root_cluster_01","rock_moss_set_01","dead_tree_trunk","fern_02","island_tree_02","island_tree_01")
GROUND = "forest_ground_04"


def fetch(url):
    host = urlparse(url)
    if host.scheme != "https" or host.hostname not in {"api.polyhaven.com","dl.polyhaven.org"}:
        raise ValueError(url)
    for attempt in range(4):
        try:
            with urlopen(Request(url, headers={"User-Agent":"ProjectDharma/1.0 (Unreal asset preparation)"}),timeout=65) as response:
                return response.read()
        except (HTTPError,URLError,TimeoutError) as error:
            wait = 0
            if isinstance(error,HTTPError):
                if error.code not in (429,500,502,503,504):
                    raise
                retry = error.headers.get("Retry-After","0")
                wait = int(retry) if retry.isnumeric() else (parsedate_to_datetime(retry)-datetime.now(timezone.utc)).total_seconds()
            if attempt == 3:
                raise
            time.sleep(max(wait,2**attempt)+random.random())


def verify(data,record):
    return len(data)==record["size"] and hashlib.md5(data).hexdigest()==record["md5"]


def acquire(name):
    folder=ROOT/name
    folder.mkdir(parents=True,exist_ok=True)
    meta=folder/"source.json"
    if not meta.exists():
        data=fetch("https://api.polyhaven.com/files/"+name)
        json.loads(data)
        meta.write_bytes(data)
    info=json.loads(meta.read_bytes())
    if name==GROUND:
        files={kind+".jpg":info[kind]["2k"]["jpg"] for kind in ("Diffuse","nor_dx","arm","Displacement")}
    else:
        model=info["gltf"]["2k"]["gltf"]
        files={name+".gltf":model,**model["include"]}
    manifest={}
    for relative,record in files.items():
        path=(folder/PurePosixPath(relative)).resolve()
        if folder.resolve() not in path.parents:
            raise ValueError(relative)
        path.parent.mkdir(parents=True,exist_ok=True)
        data=path.read_bytes() if path.exists() else b""
        if not verify(data,record):
            if path.exists():
                raise ValueError(f"Local file differs, preserved {path}")
            data=fetch(record["url"])
            if not verify(data,record):
                raise ValueError("Checksum mismatch for "+relative)
            temp=path.with_suffix(path.suffix+".part")
            temp.write_bytes(data)
            temp.replace(path)
        manifest[relative]=hashlib.sha256(data).hexdigest()
        print(name,relative,len(data),flush=True)
    if name!=GROUND:
        scene=json.loads((folder/(name+".gltf")).read_bytes())
        for ref in scene["images"]+scene["buffers"]:
            if ref["uri"] not in files:
                raise ValueError("Unresolved "+ref["uri"])
        if not scene["meshes"]:
            raise ValueError("Empty geometry")
    return manifest


if __name__=="__main__":
    manifest={name:acquire(name) for name in (GROUND,*MODELS)}
    (ROOT/"verified.json").write_text(json.dumps(manifest,indent=2))
