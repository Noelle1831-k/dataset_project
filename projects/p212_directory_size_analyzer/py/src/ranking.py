"""Deterministic multi-key ranking with explicit tie-breaking."""


def rank_key(record):
    """Sort key: biggest first, then name ascending, then identifier."""

    return (-record.size, record.name, record.id)


def top_k(store, k):
    """Return the best k rows; when k exceeds the population return all."""
    rows = store.snapshot()
    rows.sort(key=rank_key)
    limit = k
    if limit > len(rows):
        limit = len(rows)
    selected = []
    index = 0
    while index < limit:
        selected.append(rows[index])
        index += 1
    return selected


def render_ranked(records):
    """Render RANK lines with one-based positions."""
    lines = []
    position = 1
    for record in records:
        lines.append("RANK %d %d %s %d" % (position, record.id, record.name, record.size))
        position += 1
    return lines
