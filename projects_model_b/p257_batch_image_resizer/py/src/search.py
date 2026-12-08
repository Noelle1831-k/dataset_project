"""Predicate filtering and deterministic effective-area ranking."""


def matches_record(record, fmt, min_w, min_h):
    """Check one record against the format and effective-size predicate."""
    width, height = record.effective_size()
    if fmt != "ANY" and record.fmt != fmt:
        return False
    if width < min_w or height < min_h:
        return False
    return True


def filter_records(records, fmt, min_w, min_h):
    """Select and order records by format, minimum dimensions, area and ID."""
    rows = []
    for record in records:
        if not matches_record(record, fmt, min_w, min_h):
            continue
        rows.append(record)
    rows.sort(key=lambda row: (-row.area(), row.ident))
    return rows


def leaderboard(records, limit):
    """Take the first k rows from the canonical full ranking."""
    rows = filter_records(records, "ANY", 0, 0)
    if limit >= len(rows):
        return rows
    return rows[:limit]
