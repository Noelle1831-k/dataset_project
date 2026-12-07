"""Deterministic multi-key ranking over tempo tracks."""

import analytics


def build_rows(store):
    rows = []
    for tid in store.ids():
        track = store.get(tid)
        values = track.bpm_values()
        count = len(values)
        delta = analytics.delta_total(values)
        if count == 0:
            avg = track.base
        else:
            avg = sum(values) // count
        rows.append((tid, delta, avg, count))
    return rows


def rank(store, k):
    rows = build_rows(store)
    rows.sort(key=lambda row: (-row[1], -row[2], row[0]))
    if k < len(rows):
        return rows[:k]
    return rows


def format_rank(store, k):
    rows = rank(store, k)
    lines = ["RANK %d %d" % (k, len(rows))]
    pos = 1
    for row in rows:
        lines.append("#%d %s %d %d %d" % (pos, row[0], row[1], row[2], row[3]))
        pos += 1
    return "\n".join(lines)


def top_id(store, k):
    rows = rank(store, k)
    if not rows:
        return None
    return rows[0][0]
