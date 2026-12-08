"""Statistical rollups and canonical report formatting."""

import domain


def signed_div(numerator, denominator):
    """Integer division with explicit sign handling."""
    if denominator <= 0:
        return 0
    magnitude = abs(numerator) // denominator
    return magnitude if numerator >= 0 else -magnitude


def percentile(values, percent):
    """Nearest-rank percentile over an already sorted integer list."""
    count = len(values)
    if count == 0:
        return 0
    index = (percent * count + 99) // 100 - 1
    if index < 0:
        index = 0
    if index >= count:
        index = count - 1
    return values[index]


def analyze(series):
    """Build exact integer summary statistics for a series."""
    values = domain.values_of(series)
    count = len(values)
    if count == 0:
        return None
    ordered = sorted(values)
    total = 0
    for value in values:
        total += value
    middle = count // 2
    if count % 2 == 1:
        median = ordered[middle]
    else:
        median = signed_div(ordered[middle - 1] + ordered[middle], 2)
    first = series.points[0]
    last = series.points[-1]
    return {
        "id": series.ident,
        "count": count,
        "min": ordered[0],
        "max": ordered[-1],
        "mean": signed_div(total, count),
        "median": median,
        "p25": percentile(ordered, 25),
        "p75": percentile(ordered, 75),
        "first_period": first[0],
        "first_value": first[1],
        "last_period": last[0],
        "last_value": last[1],
        "delta": last[1] - first[1],
    }


def render_report(series):
    """Render one canonical OK REPORT line, or an ERR marker."""
    stats = analyze(series)
    if stats is None:
        return "ERR EMPTY"
    return ("OK REPORT id={id} count={count} min={min} max={max} "
            "mean={mean} median={median} p25={p25} p75={p75} "
            "first={first_period}:{first_value} "
            "last={last_period}:{last_value} delta={delta}").format(**stats)
