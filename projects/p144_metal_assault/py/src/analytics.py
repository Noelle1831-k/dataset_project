"""Aggregate squad statistics with integer-only mean and upper median."""

import store


def score_values(world):
    values = []
    for s in world["soldiers"]:
        values.append(s["score"])
    return values


def mean_of(values):
    if not values:
        return 0
    total = 0
    for v in values:
        total += v
    return total // len(values)


def median_of(values):
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[len(ordered) // 2]


def max_of(values):
    if not values:
        return 0
    best = values[0]
    for v in values:
        if v > best:
            best = v
    return best


def ammo_total(world):
    total = 0
    for s in world["soldiers"]:
        total += s["ammo"]
    return total


def stats_report(world):
    living = store.living_enemies(world)
    values = score_values(world)
    kills = store.squad_kills(world)
    score = store.squad_score(world)
    return "STATS soldiers=%d enemies_alive=%d enemies_total=%d kills=%d score_total=%d " \
           "score_mean=%d score_median=%d score_max=%d funds=%d ammo_total=%d" % (
               len(world["soldiers"]), len(living), len(world["enemies"]),
               kills, score, mean_of(values), median_of(values), max_of(values),
               world["funds"], ammo_total(world),
           )
