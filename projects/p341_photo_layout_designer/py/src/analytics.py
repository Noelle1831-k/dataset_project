"""Aggregate layout statistics with exact integer arithmetic."""


def area_list(state):
    """Areas of every tile, ascending, using an explicit insertion sort."""
    areas = []
    for tile in state.all_tiles():
        areas.append(tile.w * tile.h)
    i = 1
    while i < len(areas):
        key = areas[i]
        j = i - 1
        while j >= 0 and areas[j] > key:
            areas[j + 1] = areas[j]
            j -= 1
        areas[j + 1] = key
        i += 1
    return areas


def median_lower(areas):
    """Lower median of an already sorted list; 0 when empty."""
    if not areas:
        return 0
    return areas[(len(areas) - 1) // 2]


def coverage_bp(total_area, cw, ch):
    """Coverage in basis points, floor division on non-negative ints."""
    canvas = cw * ch
    if canvas <= 0:
        return 0
    return (total_area * 10000) // canvas


def stats_line(state):
    """Single-line STATS report with seven integer fields."""
    areas = area_list(state)
    count = len(areas)
    if count == 0:
        return "STATS 0 0 0 0 0 0 0"
    total = 0
    for value in areas:
        total += value
    mean = total // count
    median = median_lower(areas)
    biggest = areas[count - 1]
    smallest = areas[0]
    cov = coverage_bp(total, state.cw, state.ch)
    return "STATS %d %d %d %d %d %d %d" % (
        count, total, mean, median, biggest, smallest, cov)


def histogram(state, bucket):
    """Area histogram keyed by floor(area / bucket); bucket must be >= 1."""
    buckets = {}
    for tile in state.all_tiles():
        key = (tile.w * tile.h) // bucket
        buckets[key] = buckets.get(key, 0) + 1
    keys = sorted(buckets.keys())
    lines = ["HIST %d" % len(keys)]
    for key in keys:
        lines.append("%d %d" % (key, buckets[key]))
    return lines


def outer_total(state):
    """Sum of all framed outer areas — used by the export summary."""
    total = 0
    for tile in state.all_tiles():
        total += tile.outer_area()
    return total
