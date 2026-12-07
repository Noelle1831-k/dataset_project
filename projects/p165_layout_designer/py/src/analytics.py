"""Aggregate document statistics: totals, extremes, overlaps, layer histogram."""

from store import (ID_FIELD, L_FIELD, LAYER_MAX, area, boxes_overlap, layer_of,
                   sorted_ids)

LAYER_SLOTS = LAYER_MAX + 1


def total_area(shapes):
    total = 0
    for item in shapes:
        total += area(item)
    return total


def extremum(shapes, want_max):
    if not shapes:
        return "-"
    best = shapes[0]
    for item in shapes:
        current = area(item)
        reference = area(best)
        if want_max:
            better = current > reference or (current == reference and item[ID_FIELD] < best[ID_FIELD])
        else:
            better = current < reference or (current == reference and item[ID_FIELD] < best[ID_FIELD])
        if better:
            best = item
    return best[ID_FIELD]


def overlap_count(shapes):
    count = 0
    for first in range(len(shapes)):
        for second in range(first + 1, len(shapes)):
            if boxes_overlap(shapes[first], shapes[second]):
                count += 1
    return count


def layer_histogram(shapes):
    counts = [0] * LAYER_SLOTS
    for item in shapes:
        counts[layer_of(item)] += 1
    return ",".join("%d" % value for value in counts)


def stats_line(shapes):
    count = len(shapes)
    total = total_area(shapes)
    mean = 0
    if count > 0:
        mean = total // count
    return "STAT n=%d area=%d mean=%d max=%s min=%s overlaps=%d layers=%s" % (
        count, total, mean, extremum(shapes, True), extremum(shapes, False),
        overlap_count(shapes), layer_histogram(shapes))


def apply_stats(state, tokens):
    if len(tokens) != 1:
        return ["ERR ARG"]
    return [stats_line(state["shapes"])]
