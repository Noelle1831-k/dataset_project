"""Deterministic multi-key ranking for report output."""

import query


def rank_key(kind, mid, value):
    if kind == "H":
        return -value, mid
    return value, mid


def ranked_candidates(st, kind):
    items = query.metric_candidates(st, kind)
    items.sort(key=lambda pair: rank_key(kind, pair[0], pair[1]))
    return items


def top_report(st, kind, limit):
    items = ranked_candidates(st, kind)
    count = min(limit, len(items))
    lines = ["TOP " + kind + " " + str(count)]
    pos = 0
    while pos < count:
        mid, value = items[pos]
        lines.append("RANK " + str(pos + 1) + " " + mid + " " + str(value))
        pos += 1
    return lines
