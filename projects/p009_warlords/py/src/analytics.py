"""Integer-only aggregate statistics and canonical report formatting."""

import store


def collect_stats(world, owner=None):
    """Aggregate troop and gold totals plus integer measures of troops."""
    troops = []
    total_gold = 0
    for province in world["provinces"]:
        if owner is not None and province["owner"] != owner:
            continue
        troops.append(province["troops"])
        total_gold += province["gold"]
    count = len(troops)
    total_troops = sum(troops)
    if count == 0:
        mean = 0
        median = 0
        maximum = 0
    else:
        mean = total_troops // count
        troops.sort()
        if count % 2 == 1:
            median = troops[count // 2]
        else:
            median = (troops[count // 2 - 1] + troops[count // 2]) // 2
        maximum = troops[-1]
    return {
        "count": count,
        "troops": total_troops,
        "gold": total_gold,
        "mean": mean,
        "median": median,
        "max": maximum,
    }


def stats_line(world, owner=None):
    """Render one deterministic STATS line for all or one owner's holdings."""
    numbers = collect_stats(world, owner)
    return "STATS count=%d troops=%d gold=%d mean=%d median=%d max=%d" % (
        numbers["count"], numbers["troops"], numbers["gold"],
        numbers["mean"], numbers["median"], numbers["max"])


def power_total(world, owner=None):
    """Sum terrain and garrison strength without calling ranking code."""
    total = 0
    for province in world["provinces"]:
        if owner is not None and province["owner"] != owner:
            continue
        total += province["troops"] * 10 + store.score_bonus(province["terrain"])
    return total
