"""Integer-only aggregate army statistics and report formatting."""

from store import active_units, unit_power


def mean_attack(units):
    if not units:
        return 0
    total = 0
    for unit in units:
        total += unit["attack"]
    return total // len(units)


def lower_median_defense(units):
    if not units:
        return 0
    values = sorted(unit["defense"] for unit in units)
    return values[(len(values) - 1) // 2]


def strongest(units):
    best_id = "-"
    best_power = 0
    for unit in units:
        power = unit_power(unit)
        tie_break = best_id == "-" or unit["id"] < best_id
        if power > best_power or (power == best_power and tie_break):
            best_id = unit["id"]
            best_power = power
    return best_id, best_power


def run_stats(state, args):
    if len(args) != 0:
        return "ERR E_ARGS"
    if not state["initialized"]:
        return "ERR E_STATE"
    units = active_units(state)
    all_units = list(state["units"].values())
    troops = sum(unit["troops"] for unit in units)
    best_id, best_power = strongest(units)
    return "STATS " + str(state["turn"]) + " " + str(len(all_units)) + " " + \
        str(len(units)) + " " + str(troops) + " " + str(state["gold"]) + " " + \
        str(state["supply"]) + " " + str(state["morale"]) + " " + \
        str(state["battles"]) + " " + str(state["wins"]) + " " + \
        str(state["losses"]) + " " + str(mean_attack(units)) + " " + \
        str(lower_median_defense(units)) + " " + best_id + " " + str(best_power)
