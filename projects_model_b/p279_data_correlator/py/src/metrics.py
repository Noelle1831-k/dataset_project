"""Exact integer statistics, coefficient arithmetic, and output formats."""

import math

from domain import classify_strength, coefficient_direction


class MetricsError(Exception):
    """An undefined statistical computation."""

    def __init__(self, code, detail):
        super().__init__(detail)
        self.code = code


def round_div(numerator, denominator):
    """Divide with half-away-from-zero rounding and explicit sign handling."""
    if denominator == 0:
        return 0
    sign = -1 if numerator < 0 else 1
    magnitude = abs(numerator)
    base = denominator if denominator > 0 else -denominator
    value = (magnitude + base // 2) // base
    return sign * value


def _pearson_basis(left, right):
    count = min(len(left), len(right))
    sum_x = sum_y = sum_xx = sum_yy = sum_xy = 0
    for index in range(count):
        x = left[index]
        y = right[index]
        sum_x += x
        sum_y += y
        sum_xx += x * x
        sum_yy += y * y
        sum_xy += x * y
    numerator = count * sum_xy - sum_x * sum_y
    den_x = count * sum_xx - sum_x * sum_x
    den_y = count * sum_yy - sum_y * sum_y
    if den_x <= 0 or den_y <= 0:
        raise MetricsError("ZERO_VAR", "constant vector")
    ratio = numerator / math.sqrt(float(den_x) * float(den_y))
    magnitude = int(abs(ratio) * 10000.0 + 0.5)
    if magnitude > 10000:
        magnitude = 10000
    return magnitude if ratio >= 0.0 else -magnitude


def _midranks(values):
    """Assign doubled midranks so tie averages remain integers."""
    ordered = sorted((value, index) for index, value in enumerate(values))
    doubled = [0] * len(values)
    cursor = 0
    while cursor < len(ordered):
        endpoint = cursor
        while endpoint + 1 < len(ordered) and ordered[endpoint + 1][0] == ordered[cursor][0]:
            endpoint += 1
        position_sum = (cursor + 1 + endpoint + 1) * (endpoint - cursor + 1) // 2
        midrank = 2 * position_sum // (endpoint - cursor + 1)
        for slot in range(cursor, endpoint + 1):
            doubled[ordered[slot][1]] = midrank
        cursor = endpoint + 1
    return doubled


def _spearman_basis(left, right):
    count = min(len(left), len(right))
    left_rank = _midranks(left[:count])
    right_rank = _midranks(right[:count])
    if min(left_rank) == max(left_rank) or min(right_rank) == max(right_rank):
        raise MetricsError("ZERO_VAR", "constant vector")
    sum_half = 0
    for index in range(count):
        delta = left_rank[index] - right_rank[index]
        sum_half += delta * delta
    denominator = count * (count * count - 1)
    numerator = 2 * denominator - 3 * sum_half
    basis = round_div(numerator * 10000, 2 * denominator)
    return max(-10000, min(10000, basis))


def correlate_basis(left, right, method):
    """Dispatch an exact or half-up coefficient computation."""
    if min(len(left), len(right)) < 3:
        raise MetricsError("SAMPLE", "fewer than three pairs")
    if method == "spearman":
        return _spearman_basis(left, right)
    return _pearson_basis(left, right)


def _percentile(sorted_values, percent):
    count = len(sorted_values)
    position = (percent * count + 99) // 100
    position = max(1, min(count, position))
    return sorted_values[position - 1]


def describe_samples(values):
    """Return deterministic integer rollups for one sample vector."""
    count = len(values)
    if count == 0:
        return {"n": 0, "sum": 0, "min": 0, "max": 0, "mean_bp": 0,
                "median_bp": 0, "p25_bp": 0, "p75_bp": 0}
    ordered = sorted(values)
    total = sum(ordered)
    if count % 2 == 1:
        median = ordered[count // 2] * 10000
    else:
        median = (ordered[count // 2 - 1] + ordered[count // 2]) * 5000
    return {
        "n": count,
        "sum": total,
        "min": ordered[0],
        "max": ordered[-1],
        "mean_bp": round_div(total * 10000, count),
        "median_bp": median,
        "p25_bp": _percentile(ordered, 25) * 10000,
        "p75_bp": _percentile(ordered, 75) * 10000,
    }


def format_correlation(left, right, method, coeff):
    """Render the stable correlation result line."""
    count = min(len(left.samples), len(right.samples))
    return "OK CORRELATE a=%s b=%s method=%s n=%d coeff=%d strength=%s direction=%s" % (
        left.ident, right.ident, method, count, coeff,
        classify_strength(coeff), coefficient_direction(coeff))


def format_rank_header(anchor, method, count):
    """Render the rank command header."""
    return "OK RANK anchor=%s method=%s count=%d" % (
        anchor.ident, method, count)


def format_rank_row(position, ident, coeff):
    """Render one ranked candidate row."""
    return "%d id=%s coeff=%d strength=%s" % (
        position, ident, coeff, classify_strength(coeff))


def format_report(series):
    """Render one series statistics report."""
    stats = describe_samples(series.samples)
    return ("OK REPORT id=%s name=%s group=%s n=%d sum=%d min=%d max=%d "
            "mean_bp=%d median_bp=%d p25_bp=%d p75_bp=%d") % (
        series.ident, series.name, series.group, stats["n"], stats["sum"],
        stats["min"], stats["max"], stats["mean_bp"], stats["median_bp"],
        stats["p25_bp"], stats["p75_bp"])


def render_rankings(anchor, method, rows):
    """Render a complete rank command response."""
    lines = [format_rank_header(anchor, method, len(rows))]
    for index, row in enumerate(rows):
        lines.append(format_rank_row(index + 1, row["ident"], row["coeff"]))
    return lines
