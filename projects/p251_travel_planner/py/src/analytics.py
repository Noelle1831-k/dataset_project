"""Aggregate statistics over the current leg table, all integer arithmetic."""

from parser import MODES


def cmd_stats(store, args):
    if len(args) != 0:
        return ["ERR ARGS"]
    legs = store.all_sorted()
    count = len(legs)
    total_dist = 0
    total_cost = 0
    total_mins = 0
    costs = []
    mode_counts = {}
    for mode in MODES:
        mode_counts[mode] = 0
    for leg in legs:
        total_dist += leg["dist"]
        total_cost += leg["cost"]
        total_mins += leg["mins"]
        costs.append(leg["cost"])
        mode_counts[leg["mode"]] += 1

    median = 0
    mean = 0
    if count > 0:
        costs.sort()
        middle = count // 2
        if count % 2 == 1:
            median = costs[middle]
        else:
            median = (costs[middle - 1] + costs[middle]) // 2
        mean = total_mins // count

    lines = [
        "COUNT " + str(count),
        "DIST " + str(total_dist),
        "COST " + str(total_cost),
        "MINS " + str(total_mins),
        "MEDIAN_COST " + str(median),
        "MEAN_MINS " + str(mean),
    ]
    for mode in MODES:
        lines.append("MODE " + mode + " " + str(mode_counts[mode]))
    lines.append("OK STATS")
    return lines
