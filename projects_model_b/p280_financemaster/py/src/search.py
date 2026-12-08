"""Predicate filtering, range scanning, multi-key sorting and top-K."""

from domain import STATUS_OK, STATUS_VOID


def matches(item, kind, low, high, status):
    """Evaluate the composite predicate for one ledger entry."""
    if status == "ok" and item.status != STATUS_OK:
        return False
    if status == "void" and item.status != STATUS_VOID:
        return False
    if kind and item.kind != kind:
        return False
    if low is not None and item.amount < low:
        return False
    if high is not None and item.amount > high:
        return False
    return True


def filter_actions(items, kind=None, low=None, high=None, status="all"):
    """Return every entry satisfying the predicate."""
    selected = []
    for item in items:
        if matches(item, kind, low, high, status):
            selected.append(item)
    return selected


def sort_actions(items, mode="id"):
    """Sort by identifier, ascending amount, or descending leaderboard."""
    if mode == "top":
        return sorted(items, key=lambda item: (-item.amount, item.id))
    if mode == "amount":
        return sorted(items, key=lambda item: (item.amount, item.id))
    return sorted(items, key=lambda item: item.id)


def run_query(items, kind=None, low=None, high=None, status="all",
              mode="id", limit=0):
    """Execute a filtered, sorted query and report emitted row count."""
    rows = sort_actions(filter_actions(items, kind, low, high, status), mode)
    if limit > 0 and len(rows) > limit:
        rows = rows[:limit]
    return rows, len(rows)


def top_k(items, k):
    """Leaderboard shorthand over live entries."""
    return run_query(items, status="ok", mode="top", limit=k)
