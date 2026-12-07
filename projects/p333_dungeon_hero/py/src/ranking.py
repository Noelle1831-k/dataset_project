"""Deterministic scoring, ranking and top-K cutoffs."""

import store


def score(room):
    """Composite dungeon value; enemy health reduces the score."""
    return room["gold"] * 3 + room["depth"] * 2 + room["key"] * 5 - room["ehp"]


def comparator_key(room):
    """Explicit two-key ordering: score descending, identifier ascending."""
    return (-score(room), room["id"])


def ranked_ids(state):
    rooms = [store.lookup(state, rid) for rid in store.all_ids(state)]
    rooms.sort(key=comparator_key)
    result = []
    for room in rooms:
        result.append((room["id"], score(room)))
    return result


def top(state, limit):
    rows = ranked_ids(state)
    if limit < len(rows):
        rows = rows[:limit]
    return rows


def top_line(state, limit):
    rows = top(state, limit)
    count = len(rows)
    if count == 0:
        return "TOP n=0 -"
    parts = []
    for rid, value in rows:
        parts.append(rid + ":" + str(value))
    return "TOP n=" + str(count) + " " + " ".join(parts)
