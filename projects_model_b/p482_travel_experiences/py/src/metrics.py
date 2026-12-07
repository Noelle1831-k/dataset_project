"""Statistical rollups over the catalog and canonical report formatting."""

from lexer import LexError

ACTIVE = "active"
PAUSED = "paused"


def median_cost(costs):
    """Exact integer median; even counts floor the mean of the two middles."""
    size = len(costs)
    if size == 0:
        return 0
    ordered = sorted(costs)
    if size % 2 == 1:
        return ordered[size // 2]
    left = ordered[size // 2 - 1]
    right = ordered[size // 2]
    return (left + right) // 2


def percentile_cost(costs, percent):
    """Nearest-lower-rank percentile over an ascending integer sample."""
    size = len(costs)
    if size == 0:
        return 0
    ordered = sorted(costs)
    index = ((size - 1) * percent) // 100
    return ordered[index]


def count_outliers(entries, mean_cost):
    """Count listings priced above two times the floored mean."""
    threshold = mean_cost * 2
    total = 0
    for exp in entries:
        if exp.cost > threshold:
            total += 1
    return total


def compute_report(entries):
    """Aggregate catalog counters and integer statistics into one dict."""
    size = len(entries)
    if size == 0:
        raise LexError("EMPTY")
    total_cost = 0
    total_revenue = 0
    total_slots = 0
    capacity = 0
    rating_sum = 0
    active = 0
    paused = 0
    costs = []
    for exp in entries:
        total_cost += exp.cost
        total_revenue += exp.revenue
        total_slots += exp.slots
        capacity += exp.slots + exp.bookings
        rating_sum += exp.rating_bp()
        costs.append(exp.cost)
        if exp.status == ACTIVE:
            active += 1
        elif exp.status == PAUSED:
            paused += 1
    mean_cost = total_cost // size
    return {
        "count": size,
        "active": active,
        "paused": paused,
        "slots": total_slots,
        "capacity": capacity,
        "cost": total_cost,
        "revenue": total_revenue,
        "mean_cost": mean_cost,
        "median_cost": median_cost(costs),
        "p90_cost": percentile_cost(costs, 90),
        "mean_rating_bp": rating_sum // size,
        "outliers": count_outliers(entries, mean_cost),
    }


def render_report(entries):
    """Render the single-line REPORT record from computed statistics."""
    stats = compute_report(entries)
    line = ("REPORT count=%d active=%d paused=%d slots=%d capacity=%d cost=%d "
            "revenue=%d mean_cost=%d median_cost=%d p90_cost=%d mean_rating_bp=%d "
            "outliers=%d" % (stats["count"], stats["active"], stats["paused"],
                             stats["slots"], stats["capacity"], stats["cost"],
                             stats["revenue"], stats["mean_cost"], stats["median_cost"],
                             stats["p90_cost"], stats["mean_rating_bp"], stats["outliers"]))
    return [line]
