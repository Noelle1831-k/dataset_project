"""Aggregate statistics and report line formatting."""
from domain import trunc_div


class MetricsError(Exception):
    """Statistical report precondition failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def mean_of(values):
    """Truncated-toward-zero integer average."""
    total = 0
    for value in values:
        total += value
    return trunc_div(total, len(values))


def median_of(values):
    """Middle value, or truncated average of the two middle values."""
    ordered = sorted(values)
    size = len(ordered)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return trunc_div(ordered[middle - 1] + ordered[middle], 2)


def build_report(records):
    """Compute count/mean/median/min/max/spread from calculations."""
    if not records:
        raise MetricsError("EMPTY")
    values = [calc.value for calc in records]
    mean = mean_of(values)
    median = median_of(values)
    minimum = min(values)
    maximum = max(values)
    return {
        "count": len(values),
        "mean": mean,
        "median": median,
        "min": minimum,
        "max": maximum,
        "spread": maximum - minimum,
    }


def render_report(report):
    """Canonical one-line REPORT response."""
    return ("OK REPORT count={count} mean={mean} median={median} "
            "min={min} max={max} spread={spread}").format(**report)
