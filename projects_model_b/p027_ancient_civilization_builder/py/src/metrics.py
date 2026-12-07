"""Integer statistical rollups and canonical report formatters."""

from domain import RES_KEYS, civ_score, era_name, output_total, population, structure_value


def mean(values):
    """Non-negative floor mean, or 0 for an empty sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(sorted_values):
    """Lower integer median; even samples average the two middle values."""
    if not sorted_values:
        return 0
    n = len(sorted_values)
    mid = n // 2
    if n % 2 == 1:
        return sorted_values[mid]
    return (sorted_values[mid - 1] + sorted_values[mid]) // 2


def percentile(sorted_values, pct):
    """Nearest-rank percentile over an ascending sample."""
    if not sorted_values:
        return 0
    n = len(sorted_values)
    rank = (pct * n + 99) // 100 - 1
    if rank < 0:
        rank = 0
    if rank > n - 1:
        rank = n - 1
    return sorted_values[rank]


def rollup(values):
    """Full statistical summary used by QUERY mode=report."""
    ordered = sorted(values)
    total = sum(ordered)
    return {
        "count": len(ordered),
        "sum": total,
        "mean": mean(ordered),
        "median": median(ordered),
        "min": ordered[0] if ordered else 0,
        "max": ordered[-1] if ordered else 0,
        "p95": percentile(ordered, 95),
    }


def report_lines(state, items):
    """Render the STATE-style report plus the METRIC rollup line."""
    values = [output_total(st, state["era"]) for st in items]
    stats = rollup(values)
    level_sum = sum(st["level"] for st in items)
    value_sum = sum(structure_value(st) for st in items)
    head = "REPORT turn=%d era=%s structures=%d population=%d happiness=%d score=%d" % (
        state["turn"], era_name(state["era"]), len(items), population(items),
        state["happiness"], civ_score(items, state),
    )
    for key in RES_KEYS:
        head += " %s=%d" % (key, state["res"][key])
    metric = (
        "METRIC count=%d output_sum=%d output_mean=%d output_median=%d "
        "output_min=%d output_max=%d output_p95=%d level_sum=%d value_sum=%d"
        % (
            stats["count"], stats["sum"], stats["mean"], stats["median"],
            stats["min"], stats["max"], stats["p95"], level_sum, value_sum,
        )
    )
    return [head, metric]
