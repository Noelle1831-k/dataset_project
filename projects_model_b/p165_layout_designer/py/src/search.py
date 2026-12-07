"""Element filtering, multi-key ordering, and overlap scanning."""

from domain import KINDS, overlap_area
from lexer import LexError, check_keys, parse_int

SORTS = ("id", "x", "y", "area", "layer")
FILTER_KEYS = ("kind", "minw", "maxw", "minarea", "maxarea", "sort", "top")
SORT_KEYS = {
    "id": lambda item: (item.eid,),
    "x": lambda item: (item.x, item.eid),
    "y": lambda item: (item.y, item.eid),
    "area": lambda item: (item.area, item.eid),
    "layer": lambda item: (item.layer, item.eid),
}


def decode_filter(fields):
    """Validate FILTER arguments into a predicate and ordering plan."""
    check_keys(fields, (), FILTER_KEYS)
    kind = fields.get("kind", "all")
    if kind != "all" and kind not in KINDS:
        raise LexError("ARG")
    bounds = {}
    for key, default, ceiling in (
        ("minw", 0, 9999),
        ("maxw", 9999, 9999),
        ("minarea", 0, 99999999),
        ("maxarea", 99999999, 99999999),
        ("top", None, 100000),
    ):
        bounds[key] = default if key not in fields else parse_int(fields[key], key)
        if bounds[key] is not None and not 0 <= bounds[key] <= ceiling:
            raise LexError("ARG")
    if bounds["minw"] > bounds["maxw"] or bounds["minarea"] > bounds["maxarea"]:
        raise LexError("ARG")
    sort = fields.get("sort", "id")
    if sort not in SORTS:
        raise LexError("ARG")
    return kind, bounds, sort


def apply_filter(elements, plan):
    """Return matching elements after ascending multi-key sort and top-K cut."""
    kind, bounds, sort = plan
    selected = []
    for item in elements:
        if kind != "all" and item.kind != kind:
            continue
        if item.w < bounds["minw"] or item.w > bounds["maxw"]:
            continue
        if item.area < bounds["minarea"] or item.area > bounds["maxarea"]:
            continue
        selected.append(item)
    selected.sort(key=SORT_KEYS[sort])
    top = bounds["top"]
    if top is not None:
        selected = selected[:top]
    return selected


def count_overlaps(elements):
    """Count pairs whose interiors intersect, using a stable nested scan."""
    pairs = 0
    for left in range(len(elements)):
        for right in range(left + 1, len(elements)):
            if overlap_area(elements[left], elements[right]) > 0:
                pairs += 1
    return pairs
