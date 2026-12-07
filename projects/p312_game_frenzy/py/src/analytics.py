"""Aggregate statistics: totals, integer mean, median and score extremes."""

import ranking


def median(values):
    if not values:
        return 0
    ordered = sorted(values)
    count = len(ordered)
    mid = count // 2
    if count % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def summarize(world):
    alive = 0
    total_hp = 0
    for fighter in world.fighters:
        if fighter.alive:
            alive += 1
        total_hp += fighter.hp
    total = len(world.fighters)
    dead = total - alive
    mean = total_hp // total if total > 0 else 0
    heights = [fighter.hp for fighter in world.fighters]
    middle = median(heights)
    top_score = ranking.best_score(world)
    return "OK STATS %d %d %d %d %d %d %d %d" % (
        alive, dead, total_hp, mean, middle, top_score,
        world.points, len(world.unlocked),
    )
