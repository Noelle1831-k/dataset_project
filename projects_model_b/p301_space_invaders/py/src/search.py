"""Predicate filtering and deterministic multi-key ranking."""
from domain import KINDS


def filter_roster(rows, kind=None):
    """Return rows restricted by kind, retaining identifier order."""
    if kind is None:
        return list(rows)
    return [alien for alien in rows if alien.kind == kind]


def top_aliens(rows, limit=5):
    """Rank aliens by descending points, then ascending id."""
    if limit < 1:
        return []
    ranked = sorted(rows, key=lambda alien: (-alien.points, alien.aid))
    return ranked[:limit]


def scan_kinds(rows):
    """Count each alien kind for potential aggregate displays."""
    counts = {kind: 0 for kind in KINDS}
    for alien in rows:
        if alien.kind in counts:
            counts[alien.kind] += 1
    return counts


def living_in_band(rows, low, high):
    """Select living aliens whose x coordinate is in a closed band."""
    return [alien for alien in rows
            if alien.alive and low <= alien.x <= high]
