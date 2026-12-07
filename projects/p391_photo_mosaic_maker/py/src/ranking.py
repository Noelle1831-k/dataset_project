"""Deterministic multi-key ranking of visible source tiles."""

from parser import parse_integer
from query import covered_total, tile_areas


def build_ranking(canvas, limit):
    """Return ordered (id, area, focus, share_bp) rows for visible tiles."""
    areas = tile_areas(canvas)
    total = covered_total(canvas)
    rows = []
    for slot, tile in enumerate(canvas.tiles, start=1):
        area = areas.get(slot, 0)
        if area <= 0:
            continue
        share = (10000 * area) // total if total > 0 else 0
        rows.append((tile.tid, area, tile.focus, share))
    rows.sort(key=lambda row: (-row[1], -row[2], row[0]))
    return rows[:limit]


def command_rank(state, args):
    """Format a top-K ranking response with stable tie handling."""
    if not state.has_canvas():
        return ["ERR NO_CANVAS"]
    if len(args) != 1:
        return ["ERR SYNTAX"]
    limit, error = parse_integer(args[0], 1, 512)
    if error is not None:
        return ["ERR " + error]
    rows = build_ranking(state.canvas, limit)
    output = ["OK RANK %d" % len(rows)]
    for index, row in enumerate(rows, start=1):
        output.append("R%d %s %d %d %d" % (index, row[0], row[1], row[2], row[3]))
    return output
