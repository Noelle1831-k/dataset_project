"""Deterministic multi-key ranking with identifier tie-breaking."""

METRICS = ("lines", "tags", "score")


def metric_value(snippet, by):
    if by == "lines":
        return snippet.line_count()
    if by == "tags":
        return snippet.tag_count()
    return snippet.score()


def rank_rows(store, k, by):
    """Return (position, id, value) rows for the top-k snippets."""
    cand = []
    for sid in store.ids():
        snippet = store.get(sid)
        if snippet is None:
            continue
        cand.append((metric_value(snippet, by), sid))
    cand.sort(key=lambda pair: (-pair[0], pair[1]))
    if k < len(cand):
        cand = cand[:k]
    rows = []
    pos = 1
    for value, sid in cand:
        rows.append((pos, sid, value))
        pos += 1
    return rows


def leaderboard_positions(store, by):
    """Map identifier to its full-board position, used by reports."""
    rows = rank_rows(store, store.count(), by)
    table = {}
    for pos, sid, _value in rows:
        table[sid] = pos
    return table
