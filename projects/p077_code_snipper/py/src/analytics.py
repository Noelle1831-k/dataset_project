"""Aggregate statistics over the snippet library."""

from ranking import leaderboard_positions


def median_of(values):
    """Floor median of a non-negative integer list."""
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def collect_tags(store):
    tags = []
    for sid in store.ids():
        snippet = store.get(sid)
        for tag in snippet.tags:
            if tag not in tags:
                tags.append(tag)
    return tags


def stats_rows(store):
    """Fixed-order key/value report lines."""
    total = store.count()
    line_total = 0
    rev_total = 0
    score_total = 0
    counts = []
    untagged = 0
    for sid in store.ids():
        snippet = store.get(sid)
        n = snippet.line_count()
        counts.append(n)
        line_total += n
        rev_total += snippet.revs
        score_total += snippet.score()
        if not snippet.tags:
            untagged += 1
    mean = 0
    if total > 0:
        mean = line_total // total
    rows = [
        ("snippets", total),
        ("lines", line_total),
        ("mean_lines", mean),
        ("median_lines", median_of(counts)),
        ("max_lines", max(counts) if counts else 0),
        ("min_lines", min(counts) if counts else 0),
        ("tags", len(collect_tags(store))),
        ("untagged", untagged),
        ("langs", len(store.distinct_langs())),
        ("revisions", rev_total),
        ("score", score_total),
    ]
    return rows


def report_lines(store):
    """Render stats plus the top-3 score board as `key|value` strings."""
    out = ["%s|%d" % (key, value) for key, value in stats_rows(store)]
    board = leaderboard_positions(store, "score")
    top = []
    for sid in sorted(board):
        if board[sid] <= 3:
            top.append((board[sid], sid))
    top.sort()
    for pos, sid in top:
        out.append("top%d|%s" % (pos, sid))
    return out
