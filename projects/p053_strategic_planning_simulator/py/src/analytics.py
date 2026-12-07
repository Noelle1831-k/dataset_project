"""Aggregate statistics, readiness evaluation and report formatting."""

from ranking import best_power


def collect(store):
    n_active = 0
    n_reserve = 0
    n_retired = 0
    sum_power = 0
    sum_cost = 0
    active_power = 0
    for uid in store.ids():
        unit = store.units[uid]
        if unit.status == "ACTIVE":
            n_active += 1
            active_power += unit.power
            sum_power += unit.power
            sum_cost += unit.cost
        elif unit.status == "RESERVE":
            n_reserve += 1
            sum_power += unit.power
            sum_cost += unit.cost
        else:
            n_retired += 1
    return {
        "n_active": n_active,
        "n_reserve": n_reserve,
        "n_retired": n_retired,
        "sum_power": sum_power,
        "sum_cost": sum_cost,
        "active_power": active_power,
    }


def readiness(store):
    agg = collect(store)
    score = agg["active_power"] + 3 * agg["n_active"] - 2 * agg["n_retired"]
    denom = agg["n_active"]
    if denom < 1:
        denom = 1
    avg = agg["active_power"] // denom
    units = [store.units[uid] for uid in store.ids()]
    best = best_power(units)
    return score, avg, best


def op_eval(store, args):
    if args:
        return ["ERR ARG"]
    score, avg, best = readiness(store)
    return ["EVAL %d %d %d" % (score, avg, best)]


def op_stats(store, args):
    if args:
        return ["ERR ARG"]
    agg = collect(store)
    line = "STATS %d %d %d %d %d %d %d" % (
        store.tick,
        store.budget,
        agg["n_active"],
        agg["n_reserve"],
        agg["n_retired"],
        agg["sum_power"],
        agg["sum_cost"],
    )
    return [line]
