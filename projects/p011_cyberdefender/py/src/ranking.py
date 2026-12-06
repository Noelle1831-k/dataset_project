"""Deterministic multi-key threat ranking."""

from analytics import risk_hundredths, src_counts


def rank_rows(events, min_sev):
    counts = src_counts(events)
    rows = []
    for ev in events:
        if ev.sev < min_sev:
            continue
        rows.append((risk_hundredths(ev, counts), ev.eid))
    rows.sort(key=lambda row: (-row[0], row[1]))
    return rows


def top_k(rows, limit):
    if limit <= 0 or limit >= len(rows):
        return rows
    return rows[:limit]


def compare(row_a, row_b):
    if row_a[0] != row_b[0]:
        return -1 if row_a[0] > row_b[0] else 1
    if row_a[1] < row_b[1]:
        return -1
    if row_a[1] > row_b[1]:
        return 1
    return 0
