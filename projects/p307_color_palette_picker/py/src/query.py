"""Read-only queries: palette listing and nearest-color matching."""

from parser import format_hex, trunc_div
from mutations import render_palette


def palette_query(store, pid):
    record = store.get(pid)
    if record is None:
        return ["ERR MISSING"]
    if record.palette is None:
        return ["ERR NOPALETTE"]
    return render_palette(record)


def distance_sq(a, b):
    dr = a[0] - b[0]
    dg = a[1] - b[1]
    db = a[2] - b[2]
    return dr * dr + dg * dg + db * db


def match_query(store, pid, target):
    record = store.get(pid)
    if record is None:
        return ["ERR MISSING"]
    if record.palette is None:
        return ["ERR NOPALETTE"]
    best = None
    best_dist = 0
    for entry in record.palette:
        color = (entry[0], entry[1], entry[2])
        dist = distance_sq(color, target)
        if best is None:
            best = color
            best_dist = dist
            continue
        if dist < best_dist:
            best = color
            best_dist = dist
            continue
        if dist == best_dist and format_hex(color) < format_hex(best):
            best = color
            best_dist = dist
    return ["MATCH " + format_hex(best) + " " + str(best_dist)]


def count_colors_with_palette(store):
    total = 0
    for record in store.all_photos():
        if record.palette is not None:
            total += len(record.palette)
    return total
