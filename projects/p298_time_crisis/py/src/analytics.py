"""Aggregate mission statistics with integer mean and lower median."""

from store import alive_count, dead_count, total_threat


def live_hp_list(state):
    values = []
    for enemy in state["enemies"]:
        if enemy["alive"]:
            values.append(enemy["hp"])
    return values


def integer_mean(values):
    if len(values) == 0:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def lower_median(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    index = (len(ordered) - 1) // 2
    return ordered[index]


def top_threat(state):
    best = 0
    for enemy in state["enemies"]:
        if enemy["alive"] and enemy["threat"] > best:
            best = enemy["threat"]
    return best


def kill_basis_points(state):
    if state["shots"] == 0:
        return 0
    return state["kills"] * 10000 // state["shots"]


def cmd_stats(state, args):
    if len(args) != 0:
        return "ERR ARG_COUNT"
    values = live_hp_list(state)
    line = ("OK STATS tick=%d hp=%d max_hp=%d ammo=%d ammo_cap=%d armor=%d "
            "cover=%d score=%d kills=%d shots=%d kill_bp=%d alive=%d dead=%d "
            "threat=%d avg_hp=%d med_hp=%d top_threat=%d status=%s") % (
                state["tick"], state["hp"], state["max_hp"], state["ammo"],
                state["ammo_cap"], state["armor"], state["cover"],
                state["score"], state["kills"], state["shots"],
                kill_basis_points(state), alive_count(state),
                dead_count(state), total_threat(state),
                integer_mean(values), lower_median(values), top_threat(state),
                state["status"])
    return line
