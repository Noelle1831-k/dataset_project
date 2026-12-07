"""Predicate filtering and ordered listing over the athlete store."""

from store import metric_value


def filter_records(store, metric, minimum=None):
    """Return ID-ordered records, optionally restricted by metric >= minimum."""
    records = store.all_records()
    if minimum is None:
        return records
    matched = []
    index = 0
    while index < len(records):
        athlete = records[index]
        if metric_value(athlete, metric) >= minimum:
            matched.append(athlete)
        index += 1
    return matched


def find_by_name(store, prefix):
    """Case-sensitive name-prefix scan used for deterministic diagnostics."""
    records = store.all_records()
    found = []
    for athlete in records:
        if athlete.name.startswith(prefix):
            found.append(athlete)
    return found


def page_records(records, offset, limit):
    """Return a bounded window while tolerating out-of-range offsets."""
    if offset < 0 or offset >= len(records) or limit <= 0:
        return []
    return records[offset:offset + limit]
