"""Aggregate statistics, integer means and bounding boxes."""

import query
import store


def compute(items):
    """Return (count, total, mean, minimum, maximum, bbox) for a shape list."""
    count = 0
    total = 0
    minimum = 0
    maximum = 0
    bx0 = 0
    by0 = 0
    bx1 = 0
    by1 = 0
    for shape in items:
        area = store.shape_area(shape)
        if count == 0:
            minimum = area
            maximum = area
            bx0 = shape["x"]
            by0 = shape["y"]
            bx1 = shape["x"] + shape["w"]
            by1 = shape["y"] + shape["h"]
        else:
            if area < minimum:
                minimum = area
            if area > maximum:
                maximum = area
            if shape["x"] < bx0:
                bx0 = shape["x"]
            if shape["y"] < by0:
                by0 = shape["y"]
            right = shape["x"] + shape["w"]
            bottom = shape["y"] + shape["h"]
            if right > bx1:
                bx1 = right
            if bottom > by1:
                by1 = bottom
        total += area
        count += 1
    if count == 0:
        return (0, 0, 0, 0, 0, (0, 0, 0, 0))
    mean = total // count
    return (count, total, mean, minimum, maximum, (bx0, by0, bx1, by1))


def cmd_stats(state, tokens):
    if len(tokens) > 1:
        return "ERR SYNTAX"
    group, error = query.parse_group(tokens)
    if error is not None:
        return "ERR " + error
    items = query.select(state, group)
    stats = compute(items)
    box = stats[5]
    return "STATS %d %d %d %d %d %d %d %d %d %d" % (
        group,
        stats[0],
        stats[1],
        stats[2],
        stats[3],
        stats[4],
        box[0],
        box[1],
        box[2],
        box[3],
    )
