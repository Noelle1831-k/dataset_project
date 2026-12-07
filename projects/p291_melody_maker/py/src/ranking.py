"""Deterministic note scoring and multi-key top-K ranking."""

SCALE_BONUS = 1500


def in_scale(store, pitch):
    """True when the pitch class belongs to the loaded preset scale."""
    if pitch < 0:
        return False
    return (store.mask() >> (pitch % 12)) & 1 == 1


def score(store, ev):
    """Integer score: duration/velocity weight plus a scale membership bonus."""
    base = ev.dur * ev.vel + ev.pitch * 7
    if in_scale(store, ev.pitch):
        return base + SCALE_BONUS
    return base


def rank(store, k):
    """Sort by score descending, then id ascending; keep the first k rows."""
    rows = []
    for ev in store.events:
        rows.append((ev.id, score(store, ev)))
    rows.sort(key=lambda pair: (-pair[1], pair[0]))
    limit = k
    if limit > len(rows):
        limit = len(rows)
    ranked = []
    for pos in range(limit):
        ranked.append((pos + 1, rows[pos][0], rows[pos][1]))
    return ranked
