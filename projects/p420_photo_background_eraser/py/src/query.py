"""Read-only scans: bounding box, per-row histogram, QUERY dispatch."""

import analytics
import ranking
from parser import MAX_TOP, in_range, parse_int
from store import row_counts

KINDS = ("STATS", "BBOX", "HIST", "RANK")


def bbox(canvas):
    """Inclusive bounds of retained pixels, or None when fully erased."""
    minx = -1
    miny = -1
    maxx = -1
    maxy = -1
    for y in range(canvas.h):
        for x in range(canvas.w):
            if canvas.get(x, y) != 1:
                continue
            if minx < 0 or x < minx:
                minx = x
            if miny < 0:
                miny = y
            if x > maxx:
                maxx = x
            if y > maxy:
                maxy = y
    if minx < 0:
        return None
    return (minx, miny, maxx, maxy)


def bbox_line(canvas):
    box = bbox(canvas)
    if box is None:
        return "BBOX NONE"
    parts = ["BBOX"]
    for value in box:
        parts.append(str(value))
    return " ".join(parts)


def hist_line(canvas):
    rows = row_counts(canvas)
    parts = ["HIST", str(len(rows))]
    for value in rows:
        parts.append(str(value))
    return " ".join(parts)


def op_query(engine, args):
    canvas = engine.canvas
    if canvas is None:
        return (False, "ERR NO_CANVAS")
    kind = args[0].upper()
    if kind not in KINDS:
        return (False, "ERR BAD_QUERY")
    if kind == "RANK":
        if len(args) != 2:
            return (False, "ERR BAD_ARGS")
        depth = parse_int(args[1])
        if depth is None:
            return (False, "ERR BAD_ARGS")
        if not in_range(depth, 1, MAX_TOP):
            return (False, "ERR RANGE")
        return (True, ranking.rank_line(canvas, depth))
    if len(args) != 1:
        return (False, "ERR BAD_ARGS")
    if kind == "STATS":
        return (True, analytics.stats_line(canvas))
    if kind == "BBOX":
        return (True, bbox_line(canvas))
    return (True, hist_line(canvas))
