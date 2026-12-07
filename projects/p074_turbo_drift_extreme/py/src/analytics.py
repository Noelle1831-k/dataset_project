"""Aggregate statistics and report formatting."""

from ranking import best_car


def total_score(world):
    total = 0
    for car in world["cars"]:
        total += car["score"]
    return total


def max_score(world):
    best = 0
    for car in world["cars"]:
        if car["score"] > best:
            best = car["score"]
    return best


def mean_score(world):
    count = len(world["cars"])
    if count == 0:
        return 0
    return total_score(world) // count


def sum_field(world, key):
    total = 0
    for car in world["cars"]:
        total += car[key]
    return total


def spread_score(world):
    if len(world["cars"]) == 0:
        return 0
    return max_score(world) - min_score(world)


def min_score(world):
    low = None
    for car in world["cars"]:
        if low is None or car["score"] < low:
            low = car["score"]
    if low is None:
        return 0
    return low


def stats_lines(world):
    count = len(world["cars"])
    lines = [
        "STATS %d %d %d %d %d %d"
        % (
            count,
            total_score(world),
            mean_score(world),
            max_score(world),
            sum_field(world, "drifts"),
            sum_field(world, "spins"),
        )
    ]
    top = best_car(world)
    if top is None:
        lines.append("BEST NONE")
    else:
        lines.append("BEST %d %s %d" % (top["id"], top["name"], top["score"]))
    return lines
