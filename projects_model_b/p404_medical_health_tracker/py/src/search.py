"""Predicate filtering, range scans, stable sorting, and top-K ranking."""
from typing import List, Tuple

from domain import User
from metrics import average_metric, format_rank
from registry import Registry


def latest_pairs(registry: Registry, metric: str) -> List[Tuple[int, User]]:
    """Scan users for their latest value of a metric."""
    found: List[Tuple[int, User]] = []
    for user in registry.all_users():
        record = user.latest_record(metric)
        if record is not None:
            found.append((record.value, user))
    return found


def filter_rows(registry: Registry, metric: str, low: int, high: int,
                order: str) -> List[str]:
    """Apply an inclusive predicate and deterministic two-key sort."""
    matches = [(value, user) for value, user in latest_pairs(registry, metric)
               if low <= value <= high]
    if not matches:
        return ["EMPTY FILTER"]
    if order == "desc":
        matches.sort(key=lambda pair: (-pair[0], pair[1].uid))
    else:
        matches.sort(key=lambda pair: (pair[0], pair[1].uid))
    return ["FILTER id=%s name=%s metric=%s value=%d" %
            (user.uid, user.name, metric, value)
            for value, user in matches]


def leaderboard_rows(registry: Registry, metric: str, top: int) -> List[str]:
    """Rank users by floor-average, then ID, and cap at top-K rows."""
    scored: List[Tuple[int, User]] = []
    for user in registry.all_users():
        if any(record.metric == metric for record in user.records):
            scored.append((average_metric(user, metric), user))
    if not scored:
        return ["EMPTY LEADERBOARD"]
    scored.sort(key=lambda pair: (-pair[0], pair[1].uid))
    lines: List[str] = []
    for index, (average, user) in enumerate(scored[:top], start=1):
        lines.append(format_rank(index, user, metric, average))
    return lines
