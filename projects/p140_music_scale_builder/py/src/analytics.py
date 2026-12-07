"""Aggregate statistics: totals, integer mean, lower median and distribution."""

from parser import failure


def collect(state):
    counts = []
    total = 0
    empty = 0
    for scale in state.scales:
        count = scale.count()
        counts.append(count)
        total += count
        if count == 0:
            empty += 1
    return counts, total, empty


def distribution(counts):
    buckets = {}
    for count in counts:
        if count in buckets:
            buckets[count] += 1
        else:
            buckets[count] = 1
    rows = []
    for key in sorted(buckets):
        rows.append((key, buckets[key]))
    return rows


def stats(state, req):
    if not req.arity(1):
        return failure(req)
    scales = len(state.scales)
    if scales == 0:
        return "STATS 0 0 0 0 0 0"
    counts, total, empty = collect(state)
    ordered = sorted(counts)
    mean = total // scales
    median = ordered[(scales - 1) // 2]
    maximum = ordered[-1]
    lines = ["STATS %d %d %d %d %d %d" % (scales, total, mean, median, maximum, empty)]
    for degree_count, scale_count in distribution(counts):
        lines.append("DIST %d %d" % (degree_count, scale_count))
    return "\n".join(lines)
