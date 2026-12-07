"""Predicate filtering, deterministic ranking, and top-K selection."""

from functools import cmp_to_key

SORT_KEYS = ("loc", "total", "density", "deps", "id")
ORDERS = ("asc", "desc")


def _primary(module, key):
    if key == "id":
        return module.id
    return getattr(module, key)


def _compare(left, right, key, descending):
    a = _primary(left, key)
    b = _primary(right, key)
    if a != b:
        if key == "id":
            result = -1 if a < b else 1
        else:
            result = -1 if a < b else 1
        return -result if descending else result
    if key == "id" or left.id == right.id:
        return 0
    return -1 if left.id < right.id else 1


def matches(module, lang, min_loc, max_loc):
    if lang != "ANY" and module.lang != lang:
        return False
    return min_loc <= module.loc <= max_loc


def rank_modules(modules, sort_key="loc", descending=True, limit=5):
    """Filter-ready sorter returning all matches and the requested head."""
    ordered = sorted(
        modules,
        key=cmp_to_key(lambda left, right: _compare(left, right, sort_key, descending)),
    )
    return ordered, ordered[:limit]


def select_modules(modules, lang, min_loc, max_loc, sort_key, descending, limit):
    found = []
    for module in modules:
        if matches(module, lang, min_loc, max_loc):
            found.append(module)
    ordered, shown = rank_modules(found, sort_key, descending, limit)
    return ordered, shown
