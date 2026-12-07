"""Predicate filtering, multi-key ordering and top-K selection."""

from domain import VALID_STATUSES


def matches(row, status, min_skill):
    """Conjunction of status and skill-floor predicates."""
    if status != "ALL" and row.status != status:
        return False
    return row.skill >= min_skill


def compare_rows(left, right, sort_key):
    """Deterministic multi-key comparison with identifier tie-break."""
    if sort_key == "skill":
        if left.skill != right.skill:
            return -1 if left.skill > right.skill else 1
    elif sort_key == "score":
        if left.score != right.score:
            return -1 if left.score > right.score else 1
    if left.oid == right.oid:
        return 0
    return -1 if left.oid < right.oid else 1


def sort_rows(rows, sort_key):
    """Insertion-free stable sort implemented without library comparators."""
    ordered = list(rows)
    index = 1
    while index < len(ordered):
        probe = ordered[index]
        cursor = index - 1
        while cursor >= 0:
            if compare_rows(ordered[cursor], probe, sort_key) <= 0:
                break
            ordered[cursor + 1] = ordered[cursor]
            cursor -= 1
        ordered[cursor + 1] = probe
        index += 1
    return ordered


def select_rows(registry, status, min_skill, sort_key, limit):
    """Filter, order and truncate the operative set."""
    picked = []
    for row in registry.all_rows():
        if matches(row, status, min_skill):
            picked.append(row)
    ordered = sort_rows(picked, sort_key)
    if limit is not None and limit < len(ordered):
        ordered = ordered[:limit]
    return ordered


def status_is_valid(status):
    """Accept ALL plus the three canonical lifecycle states."""
    if status == "ALL":
        return True
    return status in VALID_STATUSES


def lower_median(values):
    """Lower-middle median over an ascending integer list."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def spread_of(values):
    """Max minus min over an integer list, zero when empty."""
    if not values:
        return 0
    low = values[0]
    high = values[0]
    for value in values:
        if value < low:
            low = value
        if value > high:
            high = value
    return high - low
