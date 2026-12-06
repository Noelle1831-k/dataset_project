"""Deterministic multi-key ranking and top-K selection."""

import store


def rank_key(task):
    return (-task["priority"], -task["duration"], task["id"])


def sorted_tasks(db):
    ordered = store.all_tasks(db)
    ordered.sort(key=rank_key)
    return ordered


def top_k(db, limit):
    ordered = sorted_tasks(db)
    picked = []
    index = 0
    while index < len(ordered) and index < limit:
        picked.append(ordered[index])
        index += 1
    return picked


def rank_rows(rows):
    """Attach 1-based positions to already ranked task rows."""
    labelled = []
    position = 1
    for task in rows:
        labelled.append((position, task))
        position += 1
    return labelled
