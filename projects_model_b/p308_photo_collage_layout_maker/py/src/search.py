"""Predicate filtering, multi-key ordering, and bounded top-K selection."""

from domain import EFFECTS, frame_text
from lexer import ParseError, parse_ident, parse_int, require_exact

MAX_AREA = 100_000_000
SORT_MODES = ("area", "width", "height", "slot", "id")


def _sort_key(photo, mode):
    """Return a total-order tuple with deterministic tie breakers."""
    if mode == "area":
        return (-photo.area(), photo.template_id, photo.slot, photo.id)
    if mode == "width":
        return (-photo.w, photo.template_id, photo.slot, photo.id)
    if mode == "height":
        return (-photo.h, photo.template_id, photo.slot, photo.id)
    if mode == "slot":
        return (photo.slot, photo.template_id, photo.id)
    return (photo.id, photo.template_id, photo.slot)


def parse_filter(fields):
    """Validate an optional-key FILTER map into a normalized predicate."""
    allowed = ("template", "effect", "min_w", "max_w", "min_area",
               "max_area", "sort", "limit")
    require_exact(fields, (), allowed)
    result = {
        "template": None,
        "effect": None,
        "min_w": 0,
        "max_w": 10_000,
        "min_area": 0,
        "max_area": MAX_AREA,
        "sort": "area",
        "limit": 20,
    }
    if "template" in fields:
        result["template"] = parse_ident(fields["template"])
    if "effect" in fields:
        effect = fields["effect"].lower()
        if effect not in EFFECTS:
            raise ParseError("BAD_ARG")
        result["effect"] = effect
    for key in ("min_w", "max_w"):
        if key in fields:
            result[key] = parse_int(fields[key], 0, 10_000)
    for key in ("min_area", "max_area"):
        if key in fields:
            result[key] = parse_int(fields[key], 0, MAX_AREA)
    if result["min_w"] > result["max_w"]:
        raise ParseError("BAD_ARG")
    if result["min_area"] > result["max_area"]:
        raise ParseError("BAD_ARG")
    if "sort" in fields:
        mode = fields["sort"].lower()
        if mode not in SORT_MODES:
            raise ParseError("BAD_ARG")
        result["sort"] = mode
    if "limit" in fields:
        result["limit"] = parse_int(fields["limit"], 1, 100)
    return result


def select_layers(photos, fields):
    """Apply predicates, total ordering, and a leaderboard cutoff."""
    rule = parse_filter(fields)
    matched = []
    for photo in photos:
        if rule["template"] is not None and photo.template_id != rule["template"]:
            continue
        if rule["effect"] is not None and photo.effect != rule["effect"]:
            continue
        if photo.w < rule["min_w"] or photo.w > rule["max_w"]:
            continue
        if photo.area() < rule["min_area"] or photo.area() > rule["max_area"]:
            continue
        matched.append(photo)
    matched.sort(key=lambda photo: _sort_key(photo, rule["sort"]))
    return matched[:rule["limit"]]


def render_photo(photo):
    """Canonical one-line layer representation."""
    return (f"PHOTO id={photo.id} template={photo.template_id} "
            f"slot={photo.slot} frame={frame_text(photo)} "
            f"border={photo.border} effect={photo.effect} area={photo.area()}")
