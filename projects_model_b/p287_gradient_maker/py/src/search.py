"""Predicate filtering, range scanning and multi-key ordering."""
import lexer
from lexer import LexError

FILTER_KEYS = ("type", "min_stops", "max_stops", "min_angle", "max_angle", "sort", "limit", "mode")
SORT_KEYS = ("id", "stops", "angle")


def parse_query(fields):
    """Decode FILTER options into a validated plain dictionary."""
    query = {
        "type": None,
        "min_stops": 0,
        "max_stops": 16,
        "min_angle": 0,
        "max_angle": 359,
        "sort": "id",
        "limit": 0,
        "mode": "list",
    }
    if "type" in fields:
        query["type"] = lexer.parse_type(fields)
    for key in ("min_stops", "max_stops"):
        if key in fields:
            query[key] = lexer.parse_int(fields, key, 0, 16)
    for key in ("min_angle", "max_angle"):
        if key in fields:
            query[key] = lexer.parse_int(fields, key, 0, 359)
    if query["min_stops"] > query["max_stops"] or query["min_angle"] > query["max_angle"]:
        raise LexError("BAD_RANGE")
    if "sort" in fields:
        raw = fields["sort"].lower()
        if raw not in SORT_KEYS:
            raise LexError("BAD_ARG")
        query["sort"] = raw
    if "limit" in fields:
        query["limit"] = lexer.parse_int(fields, "limit", 1, 100)
    if "mode" in fields:
        raw = fields["mode"].lower()
        if raw not in ("list", "stats"):
            raise LexError("BAD_ARG")
        query["mode"] = raw
    return query


def matches(gradient, query):
    """Evaluate the type and range predicates for a single gradient."""
    if query["type"] is not None and gradient.gtype != query["type"]:
        return False
    count = len(gradient.stops)
    if count < query["min_stops"] or count > query["max_stops"]:
        return False
    if gradient.angle < query["min_angle"] or gradient.angle > query["max_angle"]:
        return False
    return True


def apply(registry, query):
    """Filter, order and truncate registry contents."""
    rows = [gradient for gradient in registry.all() if matches(gradient, query)]
    if query["sort"] == "stops":
        rows.sort(key=lambda gradient: (-len(gradient.stops), gradient.gid))
    elif query["sort"] == "angle":
        rows.sort(key=lambda gradient: (gradient.angle, gradient.gid))
    else:
        rows.sort(key=lambda gradient: gradient.gid)
    if query["limit"] > 0:
        rows = rows[: query["limit"]]
    return rows
