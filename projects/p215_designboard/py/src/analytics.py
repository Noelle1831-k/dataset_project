"""Aggregate statistics and deterministic export formatting."""

import parser

KINDS = ("SHAPE", "IMAGE", "ICON", "NOTE")


def totals(canvas):
    """Accumulate count, area, max area and connector totals."""
    count = 0
    area_total = 0
    area_max = 0
    for ident in canvas.elements:
        elem = canvas.elements[ident]
        area = parser.area_of(elem)
        count += 1
        area_total += area
        if area > area_max:
            area_max = area
    return {
        "count": count,
        "area_total": area_total,
        "area_max": area_max,
        "links": canvas.link_count,
    }


def floor_mean(total, count):
    """Integer floor mean over a non-negative total."""
    if count <= 0:
        return 0
    return total // count


def kind_counts(canvas):
    """Four-way histogram of element kinds in canonical order."""
    buckets = {}
    for kind in KINDS:
        buckets[kind] = 0
    for ident in canvas.elements:
        kind = canvas.elements[ident]["kind"]
        if kind in buckets:
            buckets[kind] = buckets[kind] + 1
        else:
            buckets[kind] = 1
    return buckets


def stats_lines(canvas):
    """The fixed seven-line STATS block."""
    summary = totals(canvas)
    mean = floor_mean(summary["area_total"], summary["count"])
    buckets = kind_counts(canvas)
    lines = ["OK STATS"]
    lines.append("count %d" % summary["count"])
    lines.append("area_total %d" % summary["area_total"])
    lines.append("area_mean %d" % mean)
    lines.append("area_max %d" % summary["area_max"])
    lines.append("links %d" % summary["links"])
    lines.append("kinds %d %d %d %d" % (buckets["SHAPE"], buckets["IMAGE"],
                                       buckets["ICON"], buckets["NOTE"]))
    return lines


def export_lines(canvas):
    """Header plus one row per element ordered by layer then identifier."""
    if not canvas.ready():
        return ["ERR NO_CANVAS"]
    ids = list(canvas.elements.keys())
    ids.sort(key=lambda ident: (canvas.elements[ident]["layer"], ident))
    header = "OK EXPORT %d %d %d %d" % (canvas.width, canvas.height,
                                       len(ids), canvas.link_count)
    lines = [header]
    index = 0
    while index < len(ids):
        elem = canvas.elements[ids[index]]
        lines.append("%d %s %s %d %d %d %d %d" % (
            elem["layer"], elem["id"], elem["kind"], elem["x"], elem["y"],
            elem["w"], elem["h"], elem["style"],
        ))
        index += 1
    return lines
