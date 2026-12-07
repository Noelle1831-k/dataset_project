"""Deterministic multi-key ranking of stored progressions."""

from analytics import compute_metrics


def track_score(track):
    """Complexity score used as the primary ranking key."""
    return compute_metrics(track)[4]


def ordered_tracks(store):
    """Sort by score descending, then length ascending, then id ascending."""
    rows = []
    for track in store.all_tracks():
        rows.append((track_score(track), track.length(), track.tid, track))
    rows.sort(key=lambda row: (-row[0], row[1], row[2]))
    return rows


def execute_rank(store, k):
    """Handle `RANK <k>` and emit the ranked window."""
    if k < 1 or k > 50:
        return ["ERR ARG"]
    rows = ordered_tracks(store)
    limit = k
    if limit > len(rows):
        limit = len(rows)
    lines = ["RANK %d" % limit]
    for position in range(limit):
        score, length, tid, _track = rows[position]
        lines.append("%d %s %d %d" % (position + 1, tid, score, length))
    lines.append("END")
    return lines
