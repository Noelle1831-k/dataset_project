"""Predicate filters, scans, sorted views, and top-K selection."""

def is_fragile(enemy):
    """A low-hull hostile is easy to finish and useful in summaries."""
    return enemy.hp <= 10


def nearest(state):
    ordered = sorted(state.enemies, key=lambda item: (item.distance, item.ident))
    return ordered[0] if ordered else None


def hp_in_range(state, low, high):
    return [item for item in state.enemies if low <= item.hp <= high]


def top_threat(state, limit=1):
    ranked = sorted(state.enemies, key=lambda item: (-item.speed, item.ident))
    return ranked[:limit]


def median(values):
    if not values:
        return 0
    data = sorted(values)
    middle = len(data) // 2
    if len(data) % 2:
        return data[middle]
    return (data[middle - 1] + data[middle]) // 2
