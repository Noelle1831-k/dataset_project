"""Id-ordered target-range scans and query rendering."""


def in_range(row, low, high):
    """Inclusive target predicate used by QUERY."""
    return low <= row.y and row.y <= high


def query_range(store, low, high):
    """Return matching rows sorted by ascending identifier."""
    matches = [row for row in store.all_rows() if in_range(row, low, high)]
    matches.sort(key=lambda row: row.id)
    return matches


def id_text(rows):
    """Convert ordered rows to their printable identifier tokens."""
    values = []
    for row in rows:
        values.append(str(row.id))
    return values


def query_reply(rows):
    """Render a single compact query response."""
    ids = " ".join(id_text(rows))
    return "OK n=%d ids=%s" % (len(rows), ids)


def row_ids(rows):
    """Expose identifiers for cross-command tests and diagnostics."""
    result = []
    for row in rows:
        result.append(row.id)
    return result
