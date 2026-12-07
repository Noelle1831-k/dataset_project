"""Aggregate statistics: totals, integer mean/median, extremes and score."""

from store import SECTOR_COUNT


def median_enemy(world):
    values = []
    for sec in world.sectors:
        values.append(sec["enemy"])
    values.sort()
    mid = len(values) // 2
    return values[mid]


def max_own(world):
    best = 0
    for sec in world.sectors:
        if sec["own"] > best:
            best = sec["own"]
    return best


def min_enemy(world):
    best = None
    for sec in world.sectors:
        if best is None or sec["enemy"] < best:
            best = sec["enemy"]
    return best if best is not None else 0


def battle_score(world):
    controlled = world.controlled_count()
    score = controlled * 100 + world.total_own() * 2 + world.reserve
    score = score - world.total_enemy()
    return score


def stats_lines(world):
    total_own = world.total_own()
    total_enemy = world.total_enemy()
    controlled = world.controlled_count()
    avg_enemy = total_enemy // SECTOR_COUNT
    median = median_enemy(world)
    score = battle_score(world)
    lines = ["STATS %d %d %d %d %d %d %d" % (
        total_own, total_enemy, controlled, world.reserve, avg_enemy, median, score)]
    lines.append("STATS2 %d %d %d" % (
        max_own(world), min_enemy(world), controlled * 2000))
    return lines
