"""Integer rollups, percentiles, and canonical report renderers."""

from domain import ROLE_PRO, ROLE_STUDENT


def mean_bp(values):
    """Mean in basis points using non-negative integer floor division."""
    if not values:
        return 0
    return (sum(values) * 100) // len(values)


def median_value(values):
    """Lower-middle integer median for an ascending copy of values."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90(values):
    """Nearest-rank 90th percentile for a non-empty integer sample."""
    if not values:
        return 0
    ordered = sorted(values)
    index = ((90 * len(ordered) + 99) // 100) - 1
    return ordered[index]


def statistical_summary(values, scores):
    """Build the one-line summary shared by SEARCH result sets."""
    return (
        "SUMMARY matched={0} returned={1} avgscore_bp={2} median_yoe={3} p90_yoe={4}"
    ).format(
        len(values),
        len(values),
        mean_bp(scores),
        median_value([row["yoe"] for row in values]),
        percentile90([row["yoe"] for row in values]),
    )


def search_summary(matched, returned, rows):
    """Summary uses returned rows for distribution statistics."""
    return (
        "SUMMARY matched={0} returned={1} avgscore_bp={2} median_yoe={3} p90_yoe={4}"
    ).format(
        matched,
        returned,
        mean_bp([row["score"] for row in rows]),
        median_value([row["yoe"] for row in rows]),
        percentile90([row["yoe"] for row in rows]),
    )


def render_report(registry):
    """Render four deterministic aggregate report lines."""
    users = list(registry.users.values())
    active = [row for row in users if row["active"]]
    students = [row for row in active if row["role"] == ROLE_STUDENT]
    pros = [row for row in active if row["role"] == ROLE_PRO]
    pending = registry.status_count("pending")
    accepted = registry.status_count("accepted")
    declined = registry.status_count("declined")
    resolved = accepted + declined
    accept_bp = (accepted * 10000) // resolved if resolved else 0
    yoe_values = [row["yoe"] for row in pros]
    field_counts = {}
    for row in pros:
        field_counts[row["field"]] = field_counts.get(row["field"], 0) + 1
    top_field = "none"
    top_count = 0
    for field in sorted(field_counts):
        count = field_counts[field]
        if count > top_count:
            top_field = field
            top_count = count
    return [
        "REPORT users={0} active={1} students={2} pros={3}".format(
            len(users), len(active), len(students), len(pros)
        ),
        "REQUESTS total={0} pending={1} accepted={2} declined={3} accept_bp={4}".format(
            len(registry.requests), pending, accepted, declined, accept_bp
        ),
        "YOE count={0} avg_bp={1} median={2} p90={3} max={4}".format(
            len(yoe_values), mean_bp(yoe_values), median_value(yoe_values),
            percentile90(yoe_values), max(yoe_values) if yoe_values else 0
        ),
        "FIELDS distinct={0} top={1}:{2}".format(
            len(field_counts), top_field, top_count
        ),
    ]
