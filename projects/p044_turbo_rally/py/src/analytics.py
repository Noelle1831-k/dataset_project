"""Aggregate statistics over the garage and report formatting."""

from parser import parse_count
from mutations import FINISHED, RETIRED, ERR_ARGS
from ranking import finished_rows


def count_status(store, code):
    total = 0
    for vehicle in store.vehicles:
        if vehicle["status"] == code:
            total += 1
    return total


def total_damage(store):
    total = 0
    for vehicle in store.vehicles:
        total += vehicle["damage"]
    return total


def floor_mean(values):
    """Integer mean without any floating point rounding."""
    if len(values) == 0:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def lower_median(values):
    """Lower median of an already sorted list of integers."""
    if len(values) == 0:
        return 0
    index = (len(values) - 1) // 2
    return values[index]


def time_stats(store):
    """Mean, lower median, best and worst finish times."""
    rows = finished_rows(store)
    times = [vehicle["total_ms"] for vehicle in rows]
    times.sort()
    mean = floor_mean(times)
    median = lower_median(times)
    best = times[0]
    worst = times[len(times) - 1]
    return (mean, median, best, worst, rows[0]["vid"])


def format_stats(store):
    lines = ["STATS %d %d %d %d" % (
        len(store.vehicles),
        count_status(store, FINISHED),
        count_status(store, RETIRED),
        total_damage(store),
    )]
    if count_status(store, FINISHED) > 0:
        mean, median, best, worst, best_vid = time_stats(store)
        lines.append("TIMES %d %d %d %d" % (mean, median, best, worst))
        lines.append("BEST " + best_vid)
    return lines


def do_stats(store, tokens):
    if not parse_count(tokens, 1, 1):
        return ([ERR_ARGS], False)
    return (format_stats(store), False)


def summary(store):
    """One-line diagnostic used by the router on empty garages."""
    return "GARAGE %d %d" % (len(store.vehicles), total_damage(store))
