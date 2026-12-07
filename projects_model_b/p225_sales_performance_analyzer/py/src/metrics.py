"""Statistical rollups and canonical output formatters."""


def format_deal(deal):
    """Canonical single-line rendering of a deal record."""
    return "DEAL id=%s rep=%s region=%s amount=%d units=%d status=%s" % (
        deal.deal_id,
        deal.rep,
        deal.region,
        deal.amount,
        deal.units,
        deal.status,
    )


def amounts_of(registry, status):
    """Collect the integer amounts of deals in one status."""
    values = []
    for deal in registry.all_deals():
        if deal.status == status:
            values.append(deal.amount)
    return values


def percentile(ordered, pct):
    """Nearest-rank percentile over an already sorted non-empty list."""
    if not ordered:
        return 0
    index = ((len(ordered) - 1) * pct) // 100
    return ordered[index]


def median_of(ordered):
    """Integer median: middle element, or floor mean of the two middles."""
    if not ordered:
        return 0
    count = len(ordered)
    if count % 2 == 1:
        return ordered[count // 2]
    return (ordered[count // 2 - 1] + ordered[count // 2]) // 2


def compute_report(registry):
    """Build the four REPORT lines from the current registry state."""
    total = registry.size()
    open_count = registry.count_status("OPEN")
    closed_count = registry.count_status("CLOSED")
    refunded_count = registry.count_status("REFUNDED")
    ordered = sorted(amounts_of(registry, "CLOSED"))
    revenue = registry.closed_revenue
    units = registry.closed_units
    if closed_count == 0 or not ordered:
        mean = 0
        median = 0
        p90 = 0
        peak = 0
        threshold = 0
        outliers = 0
    else:
        mean = revenue // closed_count
        median = median_of(ordered)
        p90 = percentile(ordered, 90)
        peak = ordered[-1]
        threshold = 3 * mean
        outliers = 0
        for value in ordered:
            if value > threshold:
                outliers += 1
    return [
        "REPORT deals=%d open=%d closed=%d refunded=%d" % (total, open_count, closed_count, refunded_count),
        "REVENUE cents=%d units=%d" % (revenue, units),
        "AMOUNT mean=%d median=%d p90=%d max=%d" % (mean, median, p90, peak),
        "OUTLIERS count=%d threshold=%d" % (outliers, threshold),
    ]


def format_leaderboard(rows):
    """Render the leaderboard header plus ranked rows."""
    lines = ["LEADERBOARD %d" % len(rows)]
    position = 0
    while position < len(rows):
        rep, revenue, deals = rows[position]
        position += 1
        lines.append("RANK %d rep=%s revenue=%d deals=%d" % (position, rep, revenue, deals))
    return lines


def format_selection(deals):
    """Render a COUNT header followed by each matching deal."""
    lines = ["COUNT %d" % len(deals)]
    for deal in deals:
        lines.append(format_deal(deal))
    return lines
