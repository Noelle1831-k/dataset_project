"""Exact integer data profiles and canonical result formatting."""

from domain import present_values
from lexer import CommandError, decode_int


def trunc_ratio(numerator, denominator):
    """Divide toward zero so Python matches C, C++ and JavaScript."""
    if denominator == 0:
        return 0
    magnitude = abs(numerator) // denominator
    return -magnitude if numerator < 0 else magnitude


def summarize(dataset, band=0):
    """Compute count, missingness, center, spread and outlier statistics."""
    values = present_values(dataset)
    count = len(dataset.values)
    present = len(values)
    missing = count - present
    missing_bp = (missing * 10000) // count if count else 0
    total = 0
    for value in values:
        total += value
    mean_x100 = trunc_ratio(total * 100, present)
    ordered = sorted(values)
    if not ordered:
        median_x100 = 0
        minimum = 0
        maximum = 0
    elif present % 2 == 1:
        median_x100 = ordered[present // 2] * 100
        minimum = ordered[0]
        maximum = ordered[-1]
    else:
        median_x100 = (ordered[present // 2 - 1] + ordered[present // 2]) * 50
        minimum = ordered[0]
        maximum = ordered[-1]
    outliers = 0
    for value in values:
        if abs(value * 100 - mean_x100) > band * 100:
            outliers += 1
    return {
        "count": count,
        "present": present,
        "missing": missing,
        "missing_bp": missing_bp,
        "mean_x100": mean_x100,
        "median_x100": median_x100,
        "min": minimum,
        "max": maximum,
        "range": maximum - minimum,
        "outliers": outliers,
    }


def metric_value(stats, metric):
    """Map a public ranking name to its integer statistic."""
    if metric == "mean":
        return stats["mean_x100"]
    if metric == "median":
        return stats["median_x100"]
    if metric == "missing":
        return stats["missing_bp"]
    if metric == "range":
        return stats["range"]
    if metric == "outliers":
        return stats["outliers"]
    raise CommandError("BAD_ARG")


def format_profile(dataset, band):
    """Render the stable single-line PROFILE representation."""
    stats = summarize(dataset, band)
    return (
        "OK PROFILE id={} count={} present={} missing={} missing_bp={} "
        "mean_x100={} median_x100={} min={} max={} range={} outliers={}"
    ).format(
        dataset.ident,
        stats["count"],
        stats["present"],
        stats["missing"],
        stats["missing_bp"],
        stats["mean_x100"],
        stats["median_x100"],
        stats["min"],
        stats["max"],
        stats["range"],
        stats["outliers"],
    )
