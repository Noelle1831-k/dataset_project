"""Predicate filtering and deterministic multi-key leaderboard sorting."""
import domain

SORTS = ("score", "troops", "id")


def scan_active(items):
    """Scan an iterable and retain only kingdoms in ACTIVE status."""
    result = []
    for k in items:
        if k.status == domain.ACTIVE:
            result.append(k)
    return result


def active_kingdoms(reg):
    """Filter the repository down to ACTIVE kingdoms."""
    return scan_active(reg.all())


def sort_rows(rows, sort):
    """Sort a kingdom list in place using the requested canonical order."""
    rows.sort(key=sort_key(sort))
    return rows


def sort_key(sort):
    """Build a stable descending/ascending key function."""
    if sort == "troops":
        return lambda k: (-k.troops, k.kid)
    if sort == "id":
        return lambda k: (k.kid,)
    return lambda k: (-domain.score(k), k.kid)


def leaderboard(reg, sort, limit):
    """Return the full count and the top-K ordered active kingdoms."""
    rows = active_kingdoms(reg)
    sort_rows(rows, sort)
    return len(rows), rows[:limit]
