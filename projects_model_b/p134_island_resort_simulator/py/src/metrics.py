"""Integer statistical rollups for facility portfolios."""


def mean(values):
    """Return a non-negative integer floor mean."""
    return sum(values) // len(values) if values else 0


def median(values):
    """Return the lower-middle integer median for even samples."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    """Return a nearest-rank integer percentile."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) * percent // 100]


def outliers(values):
    """Count values farther than 250 from the portfolio mean."""
    center = mean(values)
    return sum(1 for value in values if abs(value - center) > 250)


def format_stats(facilities):
    """Build the single-line portfolio statistics report."""
    appeals = [item.appeal for item in facilities]
    capacities = [item.capacity for item in facilities]
    top_id = "-"
    if facilities:
        top_id = sorted(facilities, key=lambda item: (-item.appeal, item.fid))[0].fid
    return ("STATS count=%d capacity=%d appeal_mean=%d appeal_median=%d appeal_p90=%d "
            "appeal_min=%d appeal_max=%d outliers=%d cost_total=%d top_id=%s"
            % (len(facilities), sum(capacities), mean(appeals), median(appeals),
               percentile(appeals, 90), min(appeals) if appeals else 0,
               max(appeals) if appeals else 0, outliers(appeals),
               sum(item.cost for item in facilities), top_id))
