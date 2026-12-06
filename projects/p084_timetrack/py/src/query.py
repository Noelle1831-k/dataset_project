"""Filtering, ordered scans and pagination for activity listings."""

from parser import valid_category


def collect(store, category):
    """Return entries sorted by ID, optionally restricted to one category."""
    rows = []
    for entry in store.entries_by_id():
        if category is not None and entry.category != category:
            continue
        rows.append(entry)
    return rows


def list_entries(store, category, offset, limit):
    """Apply category predicate and a zero-based offset/limit window."""
    rows = collect(store, category)
    total = len(rows)
    start = offset
    if start > total:
        start = total
    end = start + limit
    if end > total:
        end = total
    if end < start:
        end = start
    return rows[start:end]


def count_category(store, category):
    rows = collect(store, category)
    return len(rows)


def parse_filter(text):
    """Map '*' to no filter and validate a real category token."""
    if text == "*":
        return None, True
    if not valid_category(text):
        return None, False
    return text, True
