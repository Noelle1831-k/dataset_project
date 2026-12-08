"""Predicate filtering, stable multi-key sorting and top-K rendering."""

from domain import tile_label
from lexer import decode_uint
from ops import EngineError

SORT_KEYS = ("score", "value", "risk", "id")


def decode_query(fields):
    """Validate query options and apply protocol defaults."""
    kind = fields.get("kind", "all").lower()
    if kind != "all" and kind not in ("room", "corridor", "trap", "treasure"):
        raise EngineError("ERR KIND K={}".format(kind))
    minimum = decode_uint(fields.get("min_value", "0"),
                          "min_value", 0, 1000)
    maximum = decode_uint(fields.get("max_risk", "100"),
                          "max_risk", 0, 100)
    order = fields.get("sort", "score").lower()
    if order not in SORT_KEYS:
        raise EngineError("ERR ARG field=sort")
    limit = decode_uint(fields.get("top", "10"), "top", 1, 50)
    return kind, minimum, maximum, order, limit


def select_tiles(registry, kind, minimum, maximum):
    """Return filtered tiles in stable identifier order before sorting."""
    selected = []
    for tile in registry.all_tiles():
        if kind != "all" and tile.kind != kind:
            continue
        if tile.value < minimum or tile.risk > maximum:
            continue
        selected.append(tile)
    return selected


def score_of(registry, tile):
    """Resolve a tile's current score from its live link degree."""
    return tile.score(registry.degree(tile.tile_id))


def sort_tiles(registry, tiles, order):
    """Sort by the requested metric, always breaking ties by id ascending."""
    if order == "id":
        return sorted(tiles, key=lambda tile: tile.tile_id)
    if order == "risk":
        return sorted(tiles, key=lambda tile: (-tile.risk, tile.tile_id))
    if order == "value":
        return sorted(tiles, key=lambda tile: (-tile.value, tile.tile_id))
    return sorted(tiles, key=lambda tile: (
        -tile.score(registry.degree(tile.tile_id)), tile.tile_id))


def query(registry, fields):
    """Render a filtered, ordered result block with a total/shown header."""
    kind, minimum, maximum, order, limit = decode_query(fields)
    selected = select_tiles(registry, kind, minimum, maximum)
    ordered = sort_tiles(registry, selected, order)
    shown = ordered[:limit]
    lines = ["RESULT count={} shown={}".format(len(selected), len(shown))]
    for tile in shown:
        links = registry.degree(tile.tile_id)
        lines.append(tile_label(tile, links))
    return lines
