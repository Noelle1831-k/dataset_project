"""Deterministic top-K ranking with a three-part tie-break key."""

from store import MAX_TRIPS

MAX_K = MAX_TRIPS


def rank_key(trip):
    """Score descending, then cheap budget first, then id ascending."""
    return (-trip["score"], trip["budget"], trip["id"])


def clamp_k(requested, available):
    """Clamp a requested row count into the inclusive range 0..available."""
    if requested < 0:
        return 0
    if requested > available:
        return available
    return requested


def select_top(store, k):
    """Rank every trip, then return the first k rows."""
    ranked = sorted(store["trips"], key=rank_key)
    limit = clamp_k(k, len(ranked))
    return ranked[:limit]


def render_top(store, k):
    lines = []
    pos = 1
    for trip in select_top(store, k):
        lines.append(f"RANK {pos} {trip['id']} {trip['score']} {trip['budget']}")
        pos += 1
    lines.append(f"TOPN {len(lines)}")
    return lines
