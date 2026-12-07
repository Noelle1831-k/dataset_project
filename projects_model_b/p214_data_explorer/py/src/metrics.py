"""Exact integer statistics and protocol output formatting."""

from lexer import trunc_div


def median_sorted(values):
    """Median of an already ascending list, truncating even averages."""
    n = len(values)
    if n == 0:
        return 0
    middle = n // 2
    if n % 2 == 1:
        return values[middle]
    return trunc_div(values[middle - 1] + values[middle], 2)


def percentile_sorted(values, percent):
    """Lower nearest-rank percentile for a non-empty sorted list."""
    if not values:
        return 0
    index = (percent * (len(values) - 1)) // 100
    return values[index]


def summarize(dataset):
    """Compute row count, sum, mean, median, quartiles, range, outliers."""
    values = sorted(obs.value for obs in dataset.rows.values())
    n = len(values)
    if n == 0:
        return {
            "rows": 0, "sum": 0, "mean": 0, "median": 0, "p25": 0,
            "p75": 0, "min": 0, "max": 0, "outliers": 0,
        }
    total = sum(values)
    center = median_sorted(values)
    deviations = sorted(abs(value - center) for value in values)
    mad = median_sorted(deviations)
    outliers = 0
    for value in values:
        if abs(value - center) > 2 * mad:
            outliers += 1
    return {
        "rows": n,
        "sum": total,
        "mean": trunc_div(total, n),
        "median": center,
        "p25": percentile_sorted(values, 25),
        "p75": percentile_sorted(values, 75),
        "min": values[0],
        "max": values[-1],
        "outliers": outliers,
    }


def format_report(dataset_id, stats):
    """Render the canonical one-line report shape."""
    return (
        "REPORT %s rows=%d sum=%d mean=%d median=%d p25=%d p75=%d "
        "min=%d max=%d outliers=%d"
        % (
            dataset_id, stats["rows"], stats["sum"], stats["mean"],
            stats["median"], stats["p25"], stats["p75"], stats["min"],
            stats["max"], stats["outliers"],
        )
    )


def format_filter(matches):
    """Render filter totals followed by value/key ordered observation rows."""
    total = 0
    for obs in matches:
        total += obs.value
    lines = ["FILTER %d %d" % (len(matches), total)]
    for obs in matches:
        lines.append("%s %d %s" % (obs.key, obs.value, obs.tag))
    return lines


def compute_spread(stats):
    """Integer range width used by diagnostics."""
    return stats["max"] - stats["min"]
