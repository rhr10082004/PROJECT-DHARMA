"""Check the walkthrough data without loading Unreal or changing any assets."""
import re
from build_routes import ROOT, layout, routes


def validate():
    campaign = ROOT / "Source/ProjectDharma/Private/PDCampaignSubsystem.cpp"
    maps = re.findall(r'"/Game/Dharma/Maps/(\w+)"', campaign.read_text(encoding="utf-8"))
    chapters = routes()
    if len(set(maps)) != 10 or maps != [r[0] for r in chapters]:
        raise ValueError("Expected ten unique routes in native campaign order")
    for route in chapters:
        key, title, theme, names, offsets = route
        if not title or theme not in {"forest", "ridge", "bridge", "fort", "palace"}:
            raise ValueError(f"{key}: invalid title or scenery")
        if len(names) != 3 or len(offsets) != 3 or not all(s.strip() for s in names):
            raise ValueError(f"{key}: expected three named stops with offsets")
        objects = list(layout(route))
        stops = [obj for obj in objects if obj[1].startswith("Route")]
        if [obj[1] for obj in stops] != ["Route1", "Route2", "Route3"]:
            raise ValueError(f"{key}: incorrect route tags")
        # Keep each objective disc clear of the bounding boxes of nearby scenery.
        for _, tag, (x, y, _), (diameter, _, _) in stops:
            if not (0 < x < 4400 and abs(y) < objects[0][3][1] / 2):
                raise ValueError(f"{key}: {tag} outside floor")
            for _, label, (cx, cy, cz), (w, d, h) in objects:
                if label == tag or cz + h/2 <= 0 or cz - h/2 > 200:
                    continue
                if abs(cx-x) < (w+diameter)/2 and abs(cy-y) < (d+diameter)/2:
                    raise ValueError(f"{key}: {tag} overlaps {label}")
    print("Validated 10 chapter layouts and 30 objective discs")


if __name__ == "__main__":
    validate()
