"""Integer statistics and canonical output formatting."""

from lexer import fail


def mean_x100(values):
    """Return the floor of the arithmetic mean in hundredths."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return (total * 100) // len(values)


def median_x100(values):
    """Return the exact median in hundredths using integer arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle] * 100
    return (ordered[middle - 1] + ordered[middle]) * 50


def format_x100(value):
    """Render non-negative hundredths with exactly two decimals."""
    if value < 0:
        fail("RANGE", "metric<0")
    return "{}.{:02d}".format(value // 100, value % 100)


def summary_line(total, shown, values):
    """Build the deterministic FILTER summary header."""
    return "OK FILTER total={} shown={} mean={} median={}".format(
        total, shown, format_x100(mean_x100(values)),
        format_x100(median_x100(values))
    )
