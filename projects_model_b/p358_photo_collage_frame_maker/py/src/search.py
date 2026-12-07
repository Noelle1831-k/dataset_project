"""Predicate filtering and deterministic multi-key sorting."""
from functools import cmp_to_key
from domain import outer_dims, visible_area
from lexer import FRAMES, decode_choice, decode_field, decode_int


def _render(photo):
    width, height, _ = outer_dims(photo)
    return (f"ITEM id={photo.id} frame={photo.frame} placed={1 if photo.placed else 0} "
            f"layer={photo.layer} x={photo.x} y={photo.y} scale_bp={photo.scale_bp} "
            f"rot={photo.rotation} outer={width}x{height} area={visible_area(photo)}")


def _parse(args):
    params = {}
    allowed = {"placed", "frame", "layer", "min_scale", "max_scale", "sort", "order", "limit"}
    for fragment in args:
        key, raw = decode_field(fragment)
        if key is None or key not in allowed or key in params:
            return None
        if key == "placed":
            value = decode_int(raw, 0, 1)
        elif key == "frame":
            value = decode_choice(raw, FRAMES)
        elif key == "layer":
            value = decode_int(raw, 0, 9)
        elif key in ("min_scale", "max_scale"):
            value = decode_int(raw, 1000, 20000)
        elif key == "sort":
            value = raw.lower() if raw.lower() in ("id", "area", "scale", "layer") else None
        elif key == "order":
            value = raw.lower() if raw.lower() in ("asc", "desc") else None
        else:
            value = decode_int(raw, 1, 128)
        if value is None:
            return None
        params[key] = value
    if "min_scale" in params and "max_scale" in params and params["min_scale"] > params["max_scale"]:
        return None
    return params


def _sort_photos(photos, sort_key, descending):
    def area(photo):
        return visible_area(photo)

    key_fn = {"id": lambda p: p.id, "area": area,
              "scale": lambda p: p.scale_bp, "layer": lambda p: p.layer}[sort_key]

    def compare(left, right):
        a, b = key_fn(left), key_fn(right)
        if a != b:
            if descending:
                return -1 if a > b else 1
            return -1 if a < b else 1
        return -1 if left.id < right.id else (1 if left.id > right.id else 0)

    return sorted(photos, key=cmp_to_key(compare))


def run_filter(registry, args):
    """Return filter output lines or a single error line."""
    params = _parse(args)
    if params is None:
        return False, ["ERR BAD_ARGS"]
    photos = registry.ordered()
    selected = []
    for photo in photos:
        if "placed" in params and int(photo.placed) != params["placed"]:
            continue
        if "frame" in params and photo.frame != params["frame"]:
            continue
        if "layer" in params and photo.layer != params["layer"]:
            continue
        if "min_scale" in params and photo.scale_bp < params["min_scale"]:
            continue
        if "max_scale" in params and photo.scale_bp > params["max_scale"]:
            continue
        selected.append(photo)
    matched = len(selected)
    selected = _sort_photos(selected, params.get("sort", "id"), params.get("order", "asc") == "desc")
    if "limit" in params:
        selected = selected[:params["limit"]]
    lines = [f"FILTER count={len(selected)} total={matched}"] + [_render(photo) for photo in selected]
    return True, lines
