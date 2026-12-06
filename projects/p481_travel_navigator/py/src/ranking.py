"""Deterministic multi-key ranking of places by reachability."""

import query


def reachable_counts(store):
    counts = {}
    for pid in store.places:
        dist, hops, prev = query.shortest(store, pid)
        total = 0
        for other in dist:
            if other != pid and dist[other] < query.INF:
                total += 1
        counts[pid] = total
    return counts


def rank(store, limit):
    if not store.places:
        return "RANK 0"
    reach = reachable_counts(store)
    rows = []
    for pid in store.places:
        place = store.places[pid]
        rows.append((-reach[pid], -place.landmark, -store.degree(pid), pid))
    rows.sort()
    if len(rows) > limit:
        rows = rows[:limit]
    parts = []
    for reach_neg, flag_neg, degree_neg, pid in rows:
        parts.append(str(pid) + ":" + str(-reach_neg))
    return "RANK " + str(len(rows)) + " " + " ".join(parts)
