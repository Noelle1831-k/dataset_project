"""Statistical rollups and shared output formatters."""


class MixMetrics:
    """Immutable descriptive statistics for a non-negative integer sample."""

    def __init__(self, count, mean, median, maximum, spread):
        self.count = count
        self.mean = mean
        self.median = median
        self.maximum = maximum
        self.spread = spread


def summarize(values):
    """Compute floor mean, floor median, maximum, and range."""
    if not values:
        return MixMetrics(0, 0, 0, 0, 0)
    ordered = sorted(values)
    count = len(ordered)
    total = 0
    for value in ordered:
        total += value
    mean = total // count
    middle = count // 2
    if count % 2 == 1:
        median = ordered[middle]
    else:
        median = (ordered[middle - 1] + ordered[middle]) // 2
    maximum = ordered[-1]
    spread = maximum - ordered[0]
    return MixMetrics(count, mean, median, maximum, spread)


def render_mix_line(values):
    """Format the common INSPECT mix-metrics line."""
    metrics = summarize(values)
    return (f"MIX count={metrics.count} mean={metrics.mean} "
            f"median={metrics.median} max={metrics.maximum} spread={metrics.spread}")


def render_search_header(count, values):
    """Format the summary line shared by catalog searches."""
    metrics = summarize(values)
    return (f"SEARCH count={count} mean={metrics.mean} "
            f"median={metrics.median} max={metrics.maximum}")


def format_delta(preset):
    """Canonical channel-shift triplet."""
    return f"{preset.r_shift},{preset.g_shift},{preset.b_shift}"


def format_filter_line(preset, uses):
    """Render one matched catalog record."""
    return (f"FILTER id={preset.filter_id} category={preset.category} "
            f"strength={preset.strength_bp} delta={format_delta(preset)} uses={uses}")
