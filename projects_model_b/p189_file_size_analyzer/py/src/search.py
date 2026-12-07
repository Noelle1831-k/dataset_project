"""SEARCH: predicate filtering, range scans and top-K ranking."""
from domain import record_key


def in_category(record, category):
    """Wildcard or exact category predicate."""
    return category == "*" or record.category == category


def filter_records(records, category, minimum, maximum):
    """Apply category and inclusive size bounds, then canonical sort."""
    rows = []
    for record in records:
        if not in_category(record, category):
            continue
        if record.size < minimum or record.size > maximum:
            continue
        rows.append(record)
    rows.sort(key=record_key)
    return rows


def leaderboard(records, limit):
    """Return at most `limit` already-sorted records."""
    ordered = sorted(records, key=record_key)
    if limit < len(ordered):
        ordered = ordered[:limit]
    return ordered
