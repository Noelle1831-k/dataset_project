"""Aggregate statistics and their canonical report format."""

import store


def summarize(state):
    """Compute integer aggregates without floating-point rounding."""
    count = len(state["shapes"])
    total = 0
    maximum = 0
    minimum = 0
    rect = 0
    circle = 0
    tri = 0
    rotated = 0
    skewed = 0
    for shape in state["shapes"]:
        area = shape["area"]
        total += area
        if minimum == 0 or area < minimum:
            minimum = area
        if area > maximum:
            maximum = area
        if shape["kind"] == "rect":
            rect += 1
        elif shape["kind"] == "circle":
            circle += 1
        else:
            tri += 1
        if shape["rot"] != 0:
            rotated += 1
        if shape["skew"] != 0:
            skewed += 1
    average = total // count if count > 0 else 0
    return {
        "count": count,
        "total": total,
        "average": average,
        "maximum": maximum,
        "minimum": minimum,
        "rect": rect,
        "circle": circle,
        "tri": tri,
        "rotated": rotated,
        "skewed": skewed,
        "undo": len(state["history"]),
    }


def cmd_stats(state, toks):
    """Render every aggregate on one stable key=value line."""
    if len(toks) != 2:
        print("ERR SYNTAX")
        return False
    stats = summarize(state)
    print(("STATS count=%d total_area=%d avg_area=%d max_area=%d "
           "min_area=%d rect=%d circle=%d tri=%d rotated=%d skewed=%d undo=%d") % (
        stats["count"], stats["total"], stats["average"],
        stats["maximum"], stats["minimum"], stats["rect"],
        stats["circle"], stats["tri"], stats["rotated"],
        stats["skewed"], stats["undo"],
    ))
    return True
