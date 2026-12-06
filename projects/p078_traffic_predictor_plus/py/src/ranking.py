"""Deterministic multi-key ranking of segments by predicted congestion."""

from query import predict_score


def score_rows(store, hour):
    """Collect (score, id) pairs sorted by score desc then id asc."""
    rows = []
    for segment in store.all_segments():
        rows.append((predict_score(segment, hour), segment.sid))
    rows.sort(key=lambda pair: (-pair[0], pair[1]))
    return rows


def top_k(store, k, hour):
    """First k rows of the deterministic ranking, bounded by table size."""
    rows = score_rows(store, hour)
    limit = len(rows)
    if k < limit:
        limit = k
    selected = []
    index = 0
    while index < limit:
        selected.append(rows[index])
        index += 1
    return selected


def format_rank(store, k, hour):
    """Render one RANK line per entry, or the empty marker."""
    rows = top_k(store, k, hour)
    if not rows:
        return ["RANK EMPTY"]
    lines = []
    position = 1
    for score, sid in rows:
        lines.append("RANK " + str(position) + " " + sid + " " + str(score))
        position += 1
    return lines
