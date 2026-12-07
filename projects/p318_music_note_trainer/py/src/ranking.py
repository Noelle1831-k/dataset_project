"""Deterministic multi-key ranking for exercises."""

import query


def accuracy_bp(item):
    if item.attempts == 0:
        return 0
    return item.correct * 10000 // item.attempts


def rank_key(item):
    return (-accuracy_bp(item), -item.attempts, item.id)


def ranked(store, low, high, limit):
    rows = query.matching(store, low, high)
    rows.sort(key=rank_key)
    if limit > 0 and limit < len(rows):
        return rows[:limit]
    return rows


def leader_id(store, low, high):
    rows = query.matching(store, low, high)
    if not rows:
        return 0
    best = rows[0]
    for item in rows[1:]:
        if rank_key(item) < rank_key(best):
            best = item
    return best.id
