"""Order statistics, truncating integer division and deterministic ranking."""


def trunc_div(numer, denom):
    """Integer division truncating toward zero; denom must be positive."""
    if denom <= 0:
        return 0
    if numer >= 0:
        return numer // denom
    return -((-numer) // denom)


def sort_values(values):
    """Ascending numeric order for raw values."""
    return sorted(values)


def median_of(values):
    """Median of an already ascending list using integer-only arithmetic."""
    n = len(values)
    if n == 0:
        return 0
    mid = n // 2
    if n % 2 == 1:
        return values[mid]
    return trunc_div(values[mid - 1] + values[mid], 2)


def percentile_at(values, percent):
    """Nearest-rank percentile over an ascending list."""
    n = len(values)
    if n == 0:
        return 0
    span = (n - 1) * percent
    index = span // 100
    if index < 0:
        index = 0
    if index > n - 1:
        index = n - 1
    return values[index]


def rank_scores(entries, limit):
    """Sort (id, value, score) by score desc then id asc and cut to limit."""
    ordered = sorted(entries, key=lambda item: (-item[2], item[0]))
    if limit < 0:
        limit = 0
    if limit > len(ordered):
        limit = len(ordered)
    return ordered[:limit]


def score_of(deviation, denominator):
    """MAD-normalised integer score; both operands are non-negative."""
    base = denominator if denominator > 0 else 1
    return (deviation * 1000) // base
