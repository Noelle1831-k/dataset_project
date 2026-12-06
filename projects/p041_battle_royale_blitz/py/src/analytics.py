"""Aggregate statistics: totals, integer mean, squad spread, best gear."""
try:
    from . import query
except ImportError:
    import query


def hp_total(players):
    total = 0
    for p in players:
        total += p["hp"]
    return total


def hp_mean(players):
    n = len(players)
    if n == 0:
        return 0
    return hp_total(players) // n


def kills_total(players):
    total = 0
    for p in players:
        total += p["kills"]
    return total


def zone_occupancy(a, players):
    inside = 0
    for p in players:
        if p["x"] < a["zw"] and p["y"] < a["zh"]:
            inside += 1
    return inside


def stats_report(a):
    players = query.alive(a)
    alive = len(players)
    total = hp_total(players)
    mean = hp_mean(players)
    kills = kills_total(players)
    squads = query.distinct_squads(players)
    best = query.max_weapon(players)
    inside = zone_occupancy(a, players)
    lines = []
    lines.append("STATS alive " + str(alive))
    lines.append("STATS hp_total " + str(total))
    lines.append("STATS hp_mean " + str(mean))
    lines.append("STATS kills_total " + str(kills))
    lines.append("STATS squads " + str(squads))
    lines.append("STATS best_weapon " + str(best))
    lines.append("STATS in_zone " + str(inside))
    lines.append("OK STATS " + str(alive))
    return lines
