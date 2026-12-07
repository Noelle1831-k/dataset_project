"""Health metric rollups, integer risk scoring, and canonical formatters."""
from typing import Dict, List

from domain import METRIC_ORDER, User


def average_metric(user: User, metric: str) -> int:
    """Floor-average non-negative measurements, or 0 when absent."""
    total, count = 0, 0
    for record in user.records:
        if record.metric == metric:
            total += record.value
            count += 1
    return total // count if count > 0 else 0


def metric_counts(user: User) -> Dict[str, int]:
    """Count each metric's records in one pass."""
    counts = {metric: 0 for metric in METRIC_ORDER}
    for record in user.records:
        counts[record.metric] += 1
    return counts


def median(values: List[int]) -> int:
    """Exact integer median using floor division for even samples."""
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile(values: List[int], basis_points: int) -> int:
    """Nearest-rank percentile addressed by 0..10000 basis points."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) - 1) * basis_points // 10000
    return ordered[index]


def risk_score(averages: Dict[str, int], counts: Dict[str, int]) -> int:
    """Integer-only wellness risk with ideal defaults for missing data."""
    stress = averages["stress"] if counts["stress"] > 0 else 0
    sleep = averages["sleep"] if counts["sleep"] > 0 else 480
    steps = averages["steps"] if counts["steps"] > 0 else 8000
    sleep_penalty = abs(sleep - 480) // 60 * 5
    steps_penalty = max(0, 8000 - steps) // 400
    return min(100, stress + sleep_penalty + steps_penalty)


def build_report(user: User) -> str:
    """Render the single canonical aggregate report line."""
    averages = {metric: average_metric(user, metric) for metric in METRIC_ORDER}
    counts = metric_counts(user)
    risk = risk_score(averages, counts)
    return ("REPORT id=%s name=%s age=%d logs=%d risk=%d steps=%d sleep=%d "
            "nutrition=%d stress=%d exercise=%d" %
            (user.uid, user.name, user.age, len(user.records), risk,
             averages["steps"], averages["sleep"], averages["nutrition"],
             averages["stress"], averages["exercise"]))


def format_rank(rank: int, user: User, metric: str, average: int) -> str:
    """Format one deterministic leaderboard row."""
    return "RANK rank=%d id=%s name=%s avg=%d" % (
        rank, user.uid, user.name, average)
