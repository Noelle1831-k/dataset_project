"""Statistical rollups and REPORT formatting for the route catalogue."""
from domain import MODES
from lexer import allow_only


def mean_of(values):
    """Floor integer mean; callers guarantee a non-empty list."""
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(values):
    """Lower-middle median for even counts, integer floor throughout."""
    ordered = sorted(values)
    count = len(ordered)
    middle = count // 2
    if count % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_of(values, percent):
    """Nearest-rank percentile on a pre-sorted non-empty ascending list."""
    count = len(values)
    index = (count * percent + 99) // 100 - 1
    if index < 0:
        index = 0
    if index > count - 1:
        index = count - 1
    return values[index]


def mode_rollup(routes):
    """Build count and mean-cost stats per canonical mode."""
    stats = {}
    for mode in MODES:
        stats[mode] = [0, 0]
    for route in routes:
        bucket = stats[route.mode]
        bucket[0] += 1
        bucket[1] += route.cost
    return stats


def apply_report(engine, fields):
    """REPORT: catalogue-wide cost statistics plus per-mode summaries."""
    allow_only(fields, ())
    routes = engine.reg.all_routes()
    if not routes:
        return ["EMPTY REPORT"]
    costs = []
    over_budget = 0
    for route in routes:
        costs.append(route.cost)
        over_budget += route.over
    ordered = sorted(costs)
    total = 0
    for value in costs:
        total += value
    counts = engine.reg.mode_counts()
    modes = []
    for mode in MODES:
        if counts[mode] > 0:
            modes.append("%s:%d" % (mode, counts[mode]))
    head = ("REPORT count=%d total_cost=%d mean_cost=%d median_cost=%d "
            "p90_cost=%d min_cost=%d max_cost=%d over_budget=%d modes=%s") % (
                len(routes), total, mean_of(costs), median_of(ordered),
                percentile_of(ordered, 90), ordered[0], ordered[-1],
                over_budget, ",".join(modes))
    lines = [head]
    stats = mode_rollup(routes)
    for mode in MODES:
        count = stats[mode][0]
        if count == 0:
            continue
        lines.append("MODE %s count=%d mean_cost=%d" % (
            mode, count, stats[mode][1] // count))
    return lines
