"""Aggregate dungeon statistics with integer-only arithmetic."""

import store
import ranking


def lower_median(values):
    """Median using the lower middle element for even sized inputs."""
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def collect(state):
    """Fold every room into a single statistics dictionary."""
    ids = store.all_ids(state)
    total_gold = 0
    total_ehp = 0
    total_score = 0
    cleared = 0
    hidden = 0
    keys_left = 0
    max_depth = 0
    depths = []
    best_id = "-"
    best_score = 0
    first = True
    for rid in ids:
        room = store.lookup(state, rid)
        value = ranking.score(room)
        total_gold += room["gold"]
        total_ehp += room["ehp"]
        total_score += value
        keys_left += room["key"]
        depths.append(room["depth"])
        if room["cleared"] != 0:
            cleared += 1
        if room["hidden"] != 0:
            hidden += 1
        if room["depth"] > max_depth:
            max_depth = room["depth"]
        if first or value > best_score or (value == best_score and rid < best_id):
            best_id = rid
            best_score = value
            first = False
    count = len(ids)
    avg_ehp = total_ehp // count if count > 0 else 0
    return {
        "rooms": count,
        "cleared": cleared,
        "hidden": hidden,
        "keysleft": keys_left,
        "goldleft": total_gold,
        "ehpsum": total_ehp,
        "avgehp": avg_ehp,
        "maxdepth": max_depth,
        "meddepth": lower_median(depths),
        "best_id": best_id,
        "best_score": best_score,
        "total": total_score,
    }


def stats_line(state):
    data = collect(state)
    hero_gold = state["hero"]["gold"] if state["hero"] else 0
    line = "STATS rooms=" + str(data["rooms"])
    line += " cleared=" + str(data["cleared"])
    line += " hidden=" + str(data["hidden"])
    line += " keysleft=" + str(data["keysleft"])
    line += " goldleft=" + str(data["goldleft"])
    line += " ehpsum=" + str(data["ehpsum"])
    line += " avgehp=" + str(data["avgehp"])
    line += " maxdepth=" + str(data["maxdepth"])
    line += " meddepth=" + str(data["meddepth"])
    line += " best=" + data["best_id"] + ":" + str(data["best_score"])
    line += " total=" + str(data["total"])
    line += " herogold=" + str(hero_gold)
    return line
