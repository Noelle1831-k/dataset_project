"""Aggregate statistics with integer mean/median and report formatting."""

from parser import tdiv


def best_values(world):
    values = []
    for cid in world.ordered_ids():
        values.append(world.cars[cid].best)
    return values


def median_of(values):
    if not values:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    pair = ordered[mid - 1] + ordered[mid]
    return tdiv(pair, 2)


def build_stats(world):
    values = best_values(world)
    cars = len(values)
    total = 0
    peak = 0
    for value in values:
        total += value
        if value > peak:
            peak = value
    if cars > 0:
        mean = tdiv(total, cars)
    else:
        mean = 0
    report = {
        "cars": cars,
        "runs": world.runs,
        "total": total,
        "mean": mean,
        "median": median_of(values),
        "peak": peak,
        "damaged": world.damaged_count(),
    }
    return report


def stats_line(report):
    return ("STATS cars=%d runs=%d total=%d mean=%d median=%d max=%d damaged=%d"
            % (report["cars"], report["runs"], report["total"],
               report["mean"], report["median"], report["peak"],
               report["damaged"]))
