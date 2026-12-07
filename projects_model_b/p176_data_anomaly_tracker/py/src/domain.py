"""Domain entities, policy modes and anomaly scoring invariants."""
from dataclasses import dataclass, field

MODES = ("BOTH", "HIGH", "LOW")
SCORE_MAX = 10000


@dataclass
class Series:
    """One metric stream with a policy and retained integer readings."""

    ident: str
    metric: str
    baseline: int
    threshold: int
    mode: str = "BOTH"
    values: list = field(default_factory=list)
    alerts: int = 0
    total: int = 0
    low: int = 0
    high: int = 0
    latest: int = 0
    score: int = 0

    def has_samples(self):
        return len(self.values) > 0


def make_series(ident, metric, baseline, threshold, mode):
    """Build a validated series or raise ValueError for an invariant breach."""
    if not ident or not metric or threshold < 1:
        raise ValueError("BAD_ARG")
    return Series(ident, metric, baseline, threshold, mode)


def parse_mode(token):
    """Normalize one of the three supported direction policies."""
    mode = token.upper()
    if mode not in MODES:
        raise ValueError("BAD_ARG")
    return mode


def deviation(value, baseline, mode):
    """Return the non-negative policy deviation for a reading."""
    delta = value - baseline
    if mode == "HIGH":
        return max(0, delta)
    if mode == "LOW":
        return max(0, -delta)
    return abs(delta)


def score_bps(value, baseline, threshold, mode):
    """Compute a capped basis-point deviation score using floor division."""
    raw = deviation(value, baseline, mode) * SCORE_MAX
    return min(SCORE_MAX, raw // threshold)


def status_of(score):
    """Map a score to its externally visible status token."""
    return "ALERT" if score >= SCORE_MAX else "NORMAL"


def absorb_sample(series, value):
    """Append a reading, refresh aggregates and return its anomaly score."""
    series.values.append(value)
    series.total += value
    series.latest = value
    if len(series.values) == 1:
        series.low = value
        series.high = value
    else:
        series.low = min(series.low, value)
        series.high = max(series.high, value)
    series.score = score_bps(value, series.baseline, series.threshold, series.mode)
    if series.score >= SCORE_MAX:
        series.alerts += 1
    return series.score
