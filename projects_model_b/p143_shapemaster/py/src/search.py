"""Predicate filtering, multi-key ordering and limited result rendering."""
from domain import KINDS, TINTS
from lexer import LexError, ensure_keys, read_enum, read_int

FILTER_KEYS = {"kind", "layer", "tint", "min_area", "max_area", "min_w",
               "max_w", "sort", "limit"}
SORTS = ("id", "area", "layer")
MAX_AREA = 100000000


def _criteria(pairs):
    ensure_keys(pairs, FILTER_KEYS)
    kind = read_enum(pairs, "kind", KINDS)
    tint = read_enum(pairs, "tint", TINTS)
    layer = read_int(pairs, "layer", low=0, high=9)
    min_area = read_int(pairs, "min_area", low=0, high=MAX_AREA)
    max_area = read_int(pairs, "max_area", low=0, high=MAX_AREA)
    min_w = read_int(pairs, "min_w", low=1, high=10000)
    max_w = read_int(pairs, "max_w", low=1, high=10000)
    order = read_enum(pairs, "sort", SORTS, default="id")
    limit = read_int(pairs, "limit", low=1, high=1000)
    if min_area is not None and max_area is not None and min_area > max_area:
        raise LexError("RANGE")
    if min_w is not None and max_w is not None and min_w > max_w:
        raise LexError("RANGE")
    return (kind, tint, layer, min_area, max_area, min_w, max_w, order, limit)


def select_shapes(shapes, pairs):
    """Filter by all supplied predicates, then rank deterministically."""
    kind, tint, layer, min_area, max_area, min_w, max_w, order, limit = _criteria(pairs)
    chosen = []
    for shape in shapes:
        area = shape.area()
        if kind is not None and shape.kind != kind:
            continue
        if tint is not None and shape.tint != tint:
            continue
        if layer is not None and shape.layer != layer:
            continue
        if min_area is not None and area < min_area:
            continue
        if max_area is not None and area > max_area:
            continue
        if min_w is not None and shape.w < min_w:
            continue
        if max_w is not None and shape.w > max_w:
            continue
        chosen.append(shape)
    if order == "id":
        chosen.sort(key=lambda shape: shape.id)
    elif order == "area":
        chosen.sort(key=lambda shape: (-shape.area(), shape.id))
    else:
        chosen.sort(key=lambda shape: (-shape.layer, shape.id))
    if limit is not None:
        chosen = chosen[:limit]
    return chosen


def render_filter(shapes, pairs):
    """Render one canonical FILTER response line."""
    chosen = select_shapes(shapes, pairs)
    ids = ",".join(shape.id for shape in chosen)
    if not ids:
        ids = "-"
    return "OK FILTER count={} ids={}".format(len(chosen), ids)
