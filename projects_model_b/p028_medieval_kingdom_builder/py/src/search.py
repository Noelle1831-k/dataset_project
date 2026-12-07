"""Predicate filtering, multi-key sorting and top-K leaderboard selection."""

from domain import STRUCTURE_INDEX

SORT_MODES = ("score", "level", "id")


def resolve_kind(raw):
    """Map a raw type token to its index, returning `(kind, error)`."""
    if raw is None:
        return None, None
    kind = STRUCTURE_INDEX.get(raw)
    if kind is None:
        return None, "BAD_TYPE"
    return kind, None


def filter_structures(items, kind=None, minlevel=1):
    """Select structures matching an optional type and minimum level."""
    selected = []
    for item in items:
        if kind is not None and item.kind != kind:
            continue
        if item.level < minlevel:
            continue
        selected.append(item)
    return selected


def sort_structures(items, mode="score"):
    """Sort by score, level or id with deterministic tie-breaking."""
    if mode == "id":
        return sorted(items, key=lambda item: item.sid)
    if mode == "level":
        return sorted(items, key=lambda item: (-item.level, -item.score(), item.sid))
    return sorted(items, key=lambda item: (-item.score(), -item.level, item.sid))


def top_k(items, limit):
    """Return at most `limit` leading items; None means every item."""
    if limit is None or limit <= 0:
        return list(items)
    return list(items[:limit])


def valid_sort(raw):
    """True when the raw sort token names a supported ordering."""
    return raw is None or raw in SORT_MODES
