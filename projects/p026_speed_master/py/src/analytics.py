"""Aggregate lap statistics: totals, integer mean, median and extremes."""

try:
    from . import parser
except ImportError:
    import parser



def sort_times(times):
    ordered = list(times)
    for index in range(1, len(ordered)):
        value = ordered[index]
        slot = index - 1
        while slot >= 0 and ordered[slot] > value:
            ordered[slot + 1] = ordered[slot]
            slot -= 1
        ordered[slot + 1] = value
    return ordered


def median_ms(ordered):
    count = len(ordered)
    if count == 0:
        return None
    mid = count // 2
    if count % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def dash(value):
    if value is None or value < 0:
        return "-"
    return str(value)


def cmd_stats(store, stack, tokens):
    if len(tokens) != 1:
        return ["ERR ARGS"]
    lengths = []
    for lap in store.laps:
        lengths.append(lap.ms)
    ordered = sort_times(lengths)
    count = len(ordered)
    mean = None
    if count > 0:
        total = 0
        for value in ordered:
            total += value
        mean = total // count
    best = ordered[0] if count > 0 else -1
    worst = ordered[count - 1] if count > 0 else -1
    line = "STATS cars=" + str(len(store.cars))
    line += " tracks=" + str(len(store.tracks))
    line += " laps=" + str(count)
    line += " mean=" + dash(mean)
    line += " median=" + dash(median_ms(ordered))
    line += " best=" + dash(best)
    line += " worst=" + dash(worst)
    return [line]
