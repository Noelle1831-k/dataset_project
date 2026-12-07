"""Aggregate statistics over the registry: totals, floor mean, lower median, outliers."""

import query


class Stats:
    def __init__(self):
        self.count = 0
        self.total_dist = 0
        self.total_dur = 0
        self.total_cost = 0
        self.mean_cost = 0
        self.median_cost = 0
        self.outliers = 0


def compute_stats(routes):
    result = Stats()
    result.count = len(routes)
    if result.count == 0:
        return result
    costs = []
    for route in routes:
        result.total_dist += route.dist
        result.total_dur += route.dur
        result.total_cost += route.cost
        costs.append(route.cost)
    result.mean_cost = result.total_cost // result.count
    costs.sort()
    result.median_cost = costs[(result.count - 1) // 2]
    for value in costs:
        if value * result.count > 2 * result.total_cost:
            result.outliers += 1
    return result


def format_stats(mode, result):
    parts = ["OK", "STATS", mode, str(result.count), str(result.total_dist),
             str(result.total_dur), str(result.total_cost), str(result.mean_cost),
             str(result.median_cost), str(result.outliers)]
    return " ".join(parts)


def stats_command(state, mode):
    routes = query.by_mode(state, mode)
    return format_stats(mode, compute_stats(routes))


def summarize_totals(state, mode):
    """Compact totals used by stress harnesses and diagnostics."""
    routes = query.by_mode(state, mode)
    result = compute_stats(routes)
    return result.count, result.total_cost
