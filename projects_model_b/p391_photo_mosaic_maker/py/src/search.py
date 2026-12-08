"""Colour-window predicate filtering and deterministic top-K ranking."""


def window_center(bounds):
    """Integer centre of the r/g/b window."""
    return ((bounds[0] + bounds[3]) // 2,
            (bounds[1] + bounds[4]) // 2,
            (bounds[2] + bounds[5]) // 2)


def tile_distance(tile, center):
    """Manhattan distance from the window centre."""
    return (abs(tile.r - center[0])
            + abs(tile.g - center[1])
            + abs(tile.b - center[2]))


def in_window(tile, bounds):
    return (bounds[0] <= tile.r <= bounds[3]
            and bounds[1] <= tile.g <= bounds[4]
            and bounds[2] <= tile.b <= bounds[5])


def filter_tiles(registry, bounds, top):
    """Return up to top (distance, tid, stock) tuples, sorted ascending."""
    center = window_center(bounds)
    hits = []
    for tid in registry.tile_ids():
        tile = registry.tile(tid)
        if not in_window(tile, bounds):
            continue
        hits.append((tile_distance(tile, center), tid, tile.stock))
    hits.sort(key=lambda hit: (hit[0], hit[1]))
    return hits[:top]


def scan_cells(mosaic, predicate):
    """Yield (index, tile_id) for filled cells matching the predicate."""
    for index in range(mosaic.count()):
        tid = mosaic.cells[index]
        if tid is None:
            continue
        if predicate(tid):
            yield (index, tid)
