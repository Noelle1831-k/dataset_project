"""Integer statistical rollups and canonical report formatters."""

from domain import strength


def mean_bp(values):
    """Compute a non-negative floor mean."""
    total = 0
    for value in values:
        total += value
    if not values:
        return 0
    return total // len(values)


def median_bp(values):
    """Compute a floored median from a sorted copy."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90_bp(values):
    """Compute the nearest-rank 90th percentile."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (9 * len(ordered) + 9) // 10
    return ordered[rank - 1]


def metric_bundle(values):
    """Return count, mean, median, p90 and outlier totals."""
    mean = mean_bp(values)
    outliers = sum(1 for value in values if value > mean * 2)
    return {
        "count": len(values),
        "mean": mean,
        "median": median_bp(values),
        "p90": percentile90_bp(values),
        "outliers": outliers,
    }


def render_aggregate(bundle):
    """Format aggregate metrics with stable key order."""
    return ("REPORT count=%d mean_opacity=%d median_opacity=%d "
            "p90_opacity=%d outliers=%d"
            % (bundle["count"], bundle["mean"], bundle["median"],
               bundle["p90"], bundle["outliers"]))


def render_entity(entity, alert):
    """Format one stop and its derived blend strength."""
    return ("REPORT id=%s color=%s opacity=%d position=%d direction=%s "
            "strength=%d alert=%s"
            % (entity.ident, entity.color, entity.opacity, entity.position,
               entity.direction, strength(entity), alert))
