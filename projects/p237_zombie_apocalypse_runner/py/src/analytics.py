"""Aggregate statistics and report formatting."""

from parser import ParseError
from store import ZONE_COUNT


def summarise(world):
    """Count survivors, downed runners, score mass and per-zone population."""
    count = 0
    alive = 0
    total = 0
    zones = {}
    for s in world.survivors:
        count += 1
        total += s.score
        if s.alive:
            alive += 1
        if s.zone in zones:
            zones[s.zone] += 1
        else:
            zones[s.zone] = 1
    return count, alive, total, zones


def median_score(scores):
    """Lower-middle median for even sized samples, exact integer maths."""
    if not scores:
        return 0
    ordered = sorted(scores)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def busiest_zone(zones):
    """Zone holding the most survivors; ties resolve to the smallest zone."""
    best = -1
    best_count = 0
    for zone in range(ZONE_COUNT):
        count = zones.get(zone, 0)
        if count > best_count:
            best_count = count
            best = zone
    return best


def cmd_stats(world, tokens):
    """Print one aggregate report line for the whole world."""
    if len(tokens) != 1:
        raise ParseError("ARG")
    count, alive, total, zones = summarise(world)
    down = count - alive
    if count > 0:
        avg = total // count
        median = median_score([s.score for s in world.survivors])
    else:
        avg = 0
        median = 0
    return "STATS %d %d %d %d %d %d %d %d" % (count, alive, down, total, avg,
                                               median, busiest_zone(zones),
                                               world.escaped)
