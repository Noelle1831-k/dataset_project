"""Predicate filtering, multi-key sorting and top-K leaderboards."""

from domain import output_total, structure_value

SORT_KEYS = ("id", "level", "score", "output")
ORDERS = ("asc", "desc")


def filter_items(items, stype=None, min_level=None):
    """Keep structures satisfying every supplied predicate."""
    kept = []
    for st in items:
        if stype is not None and st["type"] != stype:
            continue
        if min_level is not None and st["level"] < min_level:
            continue
        kept.append(st)
    return kept


def sort_key_value(st, sort_key, era):
    """Map a structure to the integer sort key for the requested column."""
    if sort_key == "level":
        return st["level"]
    if sort_key == "score":
        return structure_value(st)
    if sort_key == "output":
        return output_total(st, era)
    return st["id"]


def sort_items(items, sort_key="id", order="asc", era=1):
    """Stable multi-key ordering with id ascending as the tie-break."""
    decorated = [(sort_key_value(st, sort_key, era), st["id"], st) for st in items]
    if sort_key == "id":
        decorated.sort(key=lambda row: row[0], reverse=(order == "desc"))
    elif order == "desc":
        decorated.sort(key=lambda row: (-row[0], row[1]))
    else:
        decorated.sort(key=lambda row: (row[0], row[1]))
    return [row[2] for row in decorated]


def take_top(items, k):
    """Trim a sorted collection to its first k entries."""
    if k <= 0:
        return items
    return items[:k]


def render_row(st, era):
    """Canonical ROW line for the query listing."""
    return "ROW id=%s type=%s level=%d output=%d value=%d" % (
        st["id"], st["type"], st["level"], output_total(st, era), structure_value(st),
    )
