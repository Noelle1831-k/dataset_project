"""Integer statistics and canonical report formatting."""
from dataclasses import dataclass

from search import unique_count


def floor_div(numerator, denominator):
    """Integer floor division that also handles negative numerators."""
    if numerator >= 0:
        return numerator // denominator
    return -(((-numerator) + denominator - 1) // denominator)


def median(values):
    """Exact floor median for a sorted, possibly empty integer sequence."""
    ordered = sorted(values)
    size = len(ordered)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    total = ordered[middle - 1] + ordered[middle]
    return floor_div(total, 2)


@dataclass
class ColumnStats:
    """Aggregates rendered for one numeric column."""

    total: int
    low: int
    high: int
    middle: int


class MetricsCalculator:
    """Computes pure integer table diagnostics."""

    @staticmethod
    def column(values):
        """Return sum, extrema, and floor median for one column."""
        if not values:
            return ColumnStats(0, 0, 0, 0)
        return ColumnStats(sum(values), min(values), max(values), median(values))

    @classmethod
    def report(cls, dataset):
        """Render a report header followed by one line per column."""
        lines = ["OK REPORT {0} rows={1} unique={2}".format(
            dataset.ident, len(dataset.rows), unique_count(dataset.rows))]
        for index, name in enumerate(dataset.columns):
            values = [row[index] for row in dataset.rows]
            stats = cls.column(values)
            lines.append("COL {0} sum={1} min={2} max={3} median={4}".format(
                name, stats.total, stats.low, stats.high, stats.middle))
        return lines


def render_report(dataset):
    """Compatibility helper for the operation layer."""
    return MetricsCalculator.report(dataset)
