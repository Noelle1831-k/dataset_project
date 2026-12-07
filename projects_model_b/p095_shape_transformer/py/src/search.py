"""Predicate filtering, deterministic sort orders, and top-K selection."""

from domain import TYPES
from lexer import parse_int, require_keys

SORTS = {"area_desc", "area_asc", "id_asc", "id_desc"}


def _sort_rows(rows, mode):
    """Sort by metric/id with an explicit stable secondary key."""
    if mode == "area_desc":
        return sorted(rows, key=lambda shape: (-shape.area(), shape.ident))
    if mode == "area_asc":
        return sorted(rows, key=lambda shape: (shape.area(), shape.ident))
    if mode == "id_desc":
        return sorted(rows, key=lambda shape: shape.ident, reverse=True)
    return sorted(rows, key=lambda shape: shape.ident)


def filter_shapes(shapes, args):
    """Return matching rows plus an error code, if any."""
    bad_key = require_keys(
        args, {"type", "min_area", "max_area", "sort", "top"}, set())
    if bad_key is not None:
        return [], bad_key
    kind = args.get("type")
    if kind is not None and kind not in TYPES:
        return [], "ARG"
    lower = 0
    upper = None
    if "min_area" in args:
        lower = parse_int(args["min_area"], 0, 2000000000)
        if lower is None:
            return [], "ARG"
    if "max_area" in args:
        upper = parse_int(args["max_area"], 0, 2000000000)
        if upper is None:
            return [], "ARG"
    if upper is not None and lower > upper:
        return [], "ARG"
    mode = args.get("sort", "id_asc")
    if mode not in SORTS:
        return [], "ARG"
    limit = None
    if "top" in args:
        limit = parse_int(args["top"], 1, 100)
        if limit is None:
            return [], "ARG"
    rows = []
    for shape in shapes:
        if kind is not None and shape.kind != kind:
            continue
        value = shape.area()
        if value < lower:
            continue
        if upper is not None and value > upper:
            continue
        rows.append(shape)
    rows = _sort_rows(rows, mode)
    if limit is not None:
        rows = rows[:limit]
    return rows, None


def leaderboard(shapes, count):
    """Return the highest-area shapes, ties broken by ascending id."""
    ordered = sorted(shapes, key=lambda shape: (-shape.area(), shape.ident))
    return ordered[:count]
