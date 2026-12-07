"""Predicate matching, inclusive range scans and row rendering."""


def matches(record, low, high, owner):
    """Inclusive byte window plus optional exact owner match."""
    if record.size < low or record.size > high:
        return False
    if owner != "*" and record.owner != owner:
        return False
    return True


def query_range(store, low, high, owner):
    """Collect matching rows and order them by ascending identifier."""
    hits = []
    for record in store.snapshot():
        if not matches(record, low, high, owner):
            continue
        hits.append(record)
    hits.sort(key=lambda row: row.id)
    return hits


def render_rows(records):
    """Render DIR rows in the canonical protocol shape."""
    lines = []
    for record in records:
        lines.append("DIR " + record.label())
    return lines
