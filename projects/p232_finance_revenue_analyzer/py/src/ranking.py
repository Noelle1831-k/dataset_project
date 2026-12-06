"""Deterministic revenue ranking with explicit tie-breaking."""

from parser import parse_int

MAX_TOP = 10000


def ranked(store):
    """Sort live sources by revenue descending, then identifier ascending."""
    rows = []
    for sid in store.ids():
        source = store.get(sid)
        if source is not None:
            rows.append(source)
    rows.sort(key=lambda row: (-row["total"], row["id"]))
    return rows


def top_lines(store, count_text):
    count = parse_int(count_text)
    if count is None or count <= 0 or count > MAX_TOP:
        return ["ERR ARG"]
    rows = ranked(store)
    if not rows:
        return ["NONE"]
    if count > len(rows):
        count = len(rows)
    lines = []
    for index in range(count):
        source = rows[index]
        lines.append("%d %s %d" % (index + 1, source["id"], source["total"]))
    return lines


def best_source(store):
    rows = ranked(store)
    if not rows:
        return None
    return rows[0]
