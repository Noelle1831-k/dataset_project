"""Aggregate statistics and pairwise overlap analysis."""


def compute_stats(store):
    """Compute total area, floor mean, bounding extents, and layer counts."""
    items = list(store.items.values())
    if not items:
        return {"count": 0, "total": 0, "mean": 0, "minx": 0, "miny": 0,
                "maxx": 0, "maxy": 0, "layers": []}
    total = 0
    minx = items[0]["x"]
    miny = items[0]["y"]
    maxx = items[0]["x"] + items[0]["w"]
    maxy = items[0]["y"] + items[0]["h"]
    for item in items:
        area = item["w"] * item["h"]
        total += area
        if item["x"] < minx:
            minx = item["x"]
        if item["y"] < miny:
            miny = item["y"]
        right = item["x"] + item["w"]
        bottom = item["y"] + item["h"]
        if right > maxx:
            maxx = right
        if bottom > maxy:
            maxy = bottom
    layers = sorted(store.layers().items())
    return {"count": len(items), "total": total, "mean": total // len(items),
            "minx": minx, "miny": miny, "maxx": maxx, "maxy": maxy,
            "layers": layers}


def intersection_area(first, second):
    """Strictly positive rectangular intersection; touching edges do not count."""
    left = max(first["x"], second["x"])
    right = min(first["x"] + first["w"], second["x"] + second["w"])
    top = max(first["y"], second["y"])
    bottom = min(first["y"] + first["h"], second["y"] + second["h"])
    width = right - left
    height = bottom - top
    if width <= 0 or height <= 0:
        return 0
    return width * height


def compute_overlap(store):
    """Scan all pairs, totaling intersections and retaining a canonical winner."""
    items = store.ordered()
    pairs = 0
    total = 0
    maximum = 0
    best = None
    for first_index in range(len(items)):
        first = items[first_index]
        for second_index in range(first_index + 1, len(items)):
            second = items[second_index]
            area = intersection_area(first, second)
            if area <= 0:
                continue
            pairs += 1
            total += area
            left_id, right_id = sorted((first["id"], second["id"]))
            key = (left_id, right_id)
            if area > maximum or (area == maximum and (best is None or key < best[0])):
                maximum = area
                best = (key, area)
    return {"pairs": pairs, "total": total, "max": maximum, "best": best}
