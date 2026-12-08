"""Statistical rollups and canonical output formatting."""


def mean(values):
    """Floor-division arithmetic mean over a sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    """Integer median, averaging the two middle samples with floor division."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    if size % 2 == 1:
        return ordered[size // 2]
    return (ordered[size // 2 - 1] + ordered[size // 2]) // 2


def percentile(values, pct):
    """Ordered-sample percentile at an integer percentage."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (pct * (len(ordered) - 1)) // 100
    return ordered[index]


def render_rows(rows):
    """Render a listing header plus one ROW line per gradient."""
    lines = ["OK FILTER count=%d" % len(rows)]
    for gradient in rows:
        lines.append("ROW " + gradient.describe())
    return lines


def render_stats(rows):
    """Render integer aggregate statistics for the filtered row set."""
    stops = [len(gradient.stops) for gradient in rows]
    total = 0
    for value in stops:
        total += value
    opacity = [gradient.opacity for gradient in rows]
    return (
        "OK STATS count=%d stops_total=%d stops_mean=%d stops_median=%d "
        "stops_p90=%d opacity_mean=%d"
        % (
            len(rows),
            total,
            mean(stops),
            median(stops),
            percentile(stops, 90),
            mean(opacity),
        )
    )
