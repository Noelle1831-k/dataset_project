"""Deterministic multi-key ranking with explicit tie-breaking."""


def compare_rank(a, b):
    """Score desc, then capital desc, then id asc. Negative means a first."""
    if a.score != b.score:
        return -1 if a.score > b.score else 1
    if a.capital != b.capital:
        return -1 if a.capital > b.capital else 1
    if a.cid != b.cid:
        return -1 if a.cid < b.cid else 1
    return 0


def insertion_sort(items):
    """Stable in-place insertion sort using the rank comparator."""
    i = 1
    while i < len(items):
        j = i
        while j > 0 and compare_rank(items[j - 1], items[j]) > 0:
            items[j - 1], items[j] = items[j], items[j - 1]
            j -= 1
        i += 1
    return items


def top_k(store, k):
    """Highest ranked active clients, limited to k entries."""
    pool = []
    for cl in store.clients:
        if not cl.active:
            continue
        if cl.score <= 0:
            continue
        pool.append(cl)
    insertion_sort(pool)
    if k >= len(pool):
        return pool
    return pool[:k]


def rank_positions(store):
    """Assign 1-based competition ranks, sharing rank on exact ties."""
    ordered = []
    for cl in store.clients:
        if cl.active:
            ordered.append(cl)
    insertion_sort(ordered)
    result = []
    pos = 1
    for cl in ordered:
        result.append((pos, cl))
        pos += 1
    return result


def best_worst(store):
    """Return the top and bottom ranked active client ids, or None each."""
    ordered = []
    for cl in store.clients:
        if cl.active:
            ordered.append(cl)
    if not ordered:
        return None, None
    insertion_sort(ordered)
    return ordered[0].cid, ordered[len(ordered) - 1].cid
