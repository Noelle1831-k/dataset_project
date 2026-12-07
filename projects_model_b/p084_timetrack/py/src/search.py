"""Predicate filtering, stable multi-key sorting, and category aggregation."""

from domain import SORT_FIELDS, direction_for


def select(entries, category=None, low=0, high=1000000):
    """Apply inclusive category and minute predicates."""
    selected = []
    for activity in entries:
        if category is not None and activity.category != category:
            continue
        if activity.minutes < low or activity.minutes > high:
            continue
        selected.append(activity)
    return selected


def sort_entries(entries, field, order):
    """Sort by a validated field with ascending id as the stable tie-breaker."""
    if field not in SORT_FIELDS:
        raise ValueError("ERR ARG")
    by_ident = sorted(entries, key=lambda activity: activity.ident)
    if field == "minutes":
        by_ident.sort(key=lambda activity: activity.minutes, reverse=order == "desc")
    elif field == "category":
        by_ident.sort(key=lambda activity: activity.category, reverse=order == "desc")
    elif order == "desc":
        by_ident = sorted(entries, key=lambda activity: activity.ident, reverse=True)
    return by_ident


def aggregated_categories(entries):
    """Group totals and counts, ordered by total descending then category."""
    buckets = {}
    for activity in entries:
        total, count = buckets.get(activity.category, (0, 0))
        buckets[activity.category] = (total + activity.minutes, count + 1)
    rows = []
    for category, values in buckets.items():
        rows.append((category, values[0], values[1]))
    rows.sort(key=lambda row: (-row[1], row[0]))
    return rows


def top_categories(entries, limit):
    """Return all groups and the deterministic top-k slice."""
    groups = aggregated_categories(entries)
    return groups, groups[:limit]


def query_rows(entries, category, low, high, field, order, limit):
    """Run the complete query pipeline and return matched count plus rows."""
    selected = select(entries, category, low, high)
    ordered = sort_entries(selected, field, order)
    return len(ordered), ordered[:limit]
