"""Statistical rollups over module line counts and output formatting."""
from domain import ERR_EMPTY


def collect_loc(registry):
    """Gather line counts in canonical name order."""
    return [registry.get(n).loc for n in registry.sorted_names()]


def mean_scaled(total, count):
    """Mean line count scaled by 100, exact integer floor division."""
    if count <= 0:
        return 0
    return (total * 100) // count


def median_loc(values):
    """Upper median of an ascending-sorted copy."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[len(ordered) // 2]


def percentile_loc(values, pct):
    """Nearest-rank percentile with an exact integer index."""
    if not values:
        return 0
    ordered = sorted(values)
    idx = (pct * len(ordered) + 99) // 100 - 1
    if idx < 0:
        idx = 0
    if idx >= len(ordered):
        idx = len(ordered) - 1
    return ordered[idx]


def outlier_count(values, floor_mean):
    """Count modules whose line count exceeds twice the floor mean."""
    if floor_mean <= 0:
        return len([v for v in values if v > 0])
    threshold = floor_mean * 2
    total = 0
    for value in values:
        if value > threshold:
            total += 1
    return total


def metrics_lines(registry):
    """Render the aggregate metric block or an empty-graph error."""
    if registry.is_empty():
        return ("ERR", ERR_EMPTY, "METRICS")
    values = collect_loc(registry)
    count = len(values)
    total = sum(values)
    floor_mean = total // count
    lines = [
        "METRICS nodes=%d loc_total=%d mean=%d median=%d p90=%d outliers=%d" % (
            count, total, mean_scaled(total, count), median_loc(values),
            percentile_loc(values, 90), outlier_count(values, floor_mean)),
        "LOC_RANGE min=%d max=%d spread=%d" % (
            min(values), max(values), max(values) - min(values)),
    ]
    return ("OK", lines)


def render_ok(parts):
    """Join a success tuple into one protocol line."""
    return "OK " + " ".join(str(p) for p in parts[1:])


def render_err(parts):
    """Join a failure tuple into one ERR protocol line."""
    return "ERR " + " ".join(str(p) for p in parts[1:])
