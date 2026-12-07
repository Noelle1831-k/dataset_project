"""Predicate filtering, deterministic sorting, and top-K scans."""
from lexer import CliError, decode_int, decode_word, require_fields
from domain import KINDS, STYLES

FILTER_FIELDS = ("kind", "style", "layer", "minx", "maxx", "sort", "order", "limit")
SORT_KEYS = ("id", "x", "y", "area", "layer")


def query(registry, fields):
    """Filter elements and return them in a stable requested order."""
    require_fields(fields, FILTER_FIELDS)
    kind = _choice(fields.get("kind"), KINDS)
    style = _choice(fields.get("style"), STYLES)
    layer = _optional_int(fields.get("layer"), 0, 99)
    minx = _optional_int(fields.get("minx"), 0, 10000)
    maxx = _optional_int(fields.get("maxx"), 0, 10000)
    if minx is not None and maxx is not None and minx > maxx:
        raise CliError("ARG")
    sort_key = _choice(fields.get("sort"), SORT_KEYS) or "id"
    order = _choice(fields.get("order"), ("asc", "desc")) or "asc"
    limit = _optional_int(fields.get("limit"), 0, 1000)

    matches = []
    for entry in registry.all_items():
        if kind is not None and entry.kind != kind:
            continue
        if style is not None and entry.style != style:
            continue
        if layer is not None and entry.layer != layer:
            continue
        if minx is not None and entry.x < minx:
            continue
        if maxx is not None and entry.x > maxx:
            continue
        matches.append(entry)

    matches.sort(key=lambda entry: _sort_key(entry, sort_key, order))
    if limit is not None:
        matches = matches[:limit]
    return matches


def _sort_key(entry, sort_key, order):
    """Build a multi-key tuple whose final tie-breaker is always id."""
    if sort_key == "id":
        return (entry.id,)
    value = {"x": entry.x, "y": entry.y, "area": entry.area(),
             "layer": entry.layer}[sort_key]
    return (-value, entry.id) if order == "desc" else (value, entry.id)


def _optional_int(text, low, high):
    """Decode an optional bounded integer field."""
    if text is None:
        return None
    return decode_int(text, low, high)


def _choice(text, allowed):
    """Decode an optional token constrained to a fixed vocabulary."""
    if text is None:
        return None
    word = decode_word(text)
    if word not in allowed:
        raise CliError("ARG")
    return word
