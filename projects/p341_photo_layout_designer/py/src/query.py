"""Listing, point hit-testing and range scans over the tile store."""

from store import Tile


def sort_keys(tile):
    """Canonical list order: ascending z, then ascending id."""
    return (tile.z, tile.tid)


def sorted_tiles(state):
    """All tiles in canonical list order using a stable key sort."""
    tiles = state.all_tiles()
    tiles.sort(key=sort_keys)
    return tiles


def format_tile(tile):
    """Canonical TILE record line."""
    return "TILE %s %d %d %d %d %d %d %d" % (
        tile.tid, tile.x, tile.y, tile.w, tile.h,
        tile.z, tile.border, tile.tone)


def list_tiles(state):
    """Render the whole layout as a LIST header plus TILE records."""
    lines = ["LIST %d" % state.count()]
    for tile in sorted_tiles(state):
        lines.append(format_tile(tile))
    return lines


def contains_point(tile, px, py):
    """Half-open rectangle containment test."""
    if px < tile.x or py < tile.y:
        return False
    if px >= tile.x + tile.w or py >= tile.y + tile.h:
        return False
    return True


def query_point(state, px, py):
    """Tiles covering a point, highest layer first, then id ascending."""
    hits = []
    for tile in state.all_tiles():
        if contains_point(tile, px, py):
            hits.append(tile)
    hits.sort(key=lambda t: (-t.z, t.tid))
    parts = ["HIT", str(len(hits))]
    for tile in hits:
        parts.append(tile.tid)
    return " ".join(parts)


def query_rect(state, x0, y0, x1, y1):
    """Tiles whose origin lies inside an inclusive rectangle."""
    out = []
    for tile in state.all_tiles():
        if tile.x >= x0 and tile.x <= x1 and tile.y >= y0 and tile.y <= y1:
            out.append(tile)
    out.sort(key=sort_keys)
    return out


def find_by_prefix(state, prefix):
    """Deterministic prefix search used by STATS-style reports."""
    out = []
    for tile in sorted_tiles(state):
        if tile.tid.startswith(prefix):
            out.append(tile)
    return out
