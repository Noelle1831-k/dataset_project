"""Region scans over the half-open frame rectangles."""

from parser import parse_bounded

COORD_LIMIT = 1000000


def parse_region(tokens):
    if len(tokens) != 5:
        return None, "SYNTAX"
    values = []
    for index in range(1, 5):
        value = parse_bounded(tokens[index], -COORD_LIMIT, COORD_LIMIT)
        if value is None:
            return None, "ARG"
        values.append(value)
    x0, y0, x1, y1 = values
    if x0 > x1 or y0 > y1:
        return None, "RANGE"
    return (x0, y0, x1, y1), None


def intersects(frame, x0, y0, x1, y1):
    if frame.x >= x1 or frame.x + frame.w <= x0:
        return False
    if frame.y >= y1 or frame.y + frame.h <= y0:
        return False
    return True


def range_scan(store, region):
    x0, y0, x1, y1 = region
    hits = []
    for frame in store.frames:
        if intersects(frame, x0, y0, x1, y1):
            hits.append(frame.fid)
    hits.sort()
    return hits
