"""Predicate scanning, deterministic multi-key ordering, and top-K slicing."""
SORT_FIELDS = ("id", "value", "count", "species")


def primary_key(item, sort_key):
    """Return the comparable primary field for one sighting."""
    if sort_key == "value":
        return item.value
    if sort_key == "count":
        return item.count
    if sort_key == "species":
        return item.species
    return item.ident


def compare_items(left, right, sort_key, order):
    """Compare by chosen key/order, always breaking ties by ascending id."""
    a = primary_key(left, sort_key)
    b = primary_key(right, sort_key)
    if a != b:
        if order == "desc":
            return -1 if a > b else 1
        return -1 if a < b else 1
    if left.ident != right.ident:
        return -1 if left.ident < right.ident else 1
    return 0


def sort_sightings(items, sort_key="id", order="asc"):
    """Insertion-sort a copy with total deterministic ordering."""
    ordered = list(items)
    for pos in range(1, len(ordered)):
        current = ordered[pos]
        scan = pos - 1
        while scan >= 0 and compare_items(ordered[scan], current, sort_key, order) > 0:
            ordered[scan + 1] = ordered[scan]
            scan -= 1
        ordered[scan + 1] = current
    return ordered


def select_sightings(items, species=None, zone=None, min_count=0, min_value=0,
                     sort_key="id", order="asc", limit=None):
    """Filter, order, and optionally truncate a sighting collection."""
    selected = []
    for item in items:
        if species is not None and item.species != species:
            continue
        if zone is not None and item.zone != zone:
            continue
        if item.count < min_count or item.value < min_value:
            continue
        selected.append(item)
    ordered = sort_sightings(selected, sort_key, order)
    if limit is not None:
        return ordered[:limit]
    return ordered
