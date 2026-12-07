"""Predicate filtering, range scanning and multi-key deterministic ranking."""

ALL_STYLES = "*"


def rank_key(item):
    """Sort key: score desc, enrolment desc, id ascending."""
    return (-item.score(), -item.enrolled, item.cid)


def matches(item, style, min_level, max_fee):
    """Evaluate the filter predicate over one class."""
    if style != ALL_STYLES and item.style != style:
        return False
    if item.level < min_level:
        return False
    return item.fee <= max_fee


def filter_classes(items, style, min_level, max_fee):
    """Return predicate hits in canonical rank order."""
    hits = []
    if not items:
        return []
    for item in items:
        if matches(item, style, min_level, max_fee):
            hits.append(item)
    hits.sort(key=rank_key)
    return hits


def leaderboard(items, top):
    """Return at most `top` classes ordered by the canonical rank key."""
    if top < 1:
        return []
    ranked = sorted(items, key=rank_key)
    return ranked[:top]
