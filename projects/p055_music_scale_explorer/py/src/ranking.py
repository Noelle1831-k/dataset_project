"""Deterministic top-K ranking by play count with id tie-breaking."""


def rank_compare(left, right):
    """Negative when left outranks right: more plays, then smaller id."""
    if left.plays != right.plays:
        return right.plays - left.plays
    if left.id < right.id:
        return -1
    if left.id > right.id:
        return 1
    return 0


def insertion_sort(scales):
    """Classic stable insertion sort over the ranking predicate."""
    arr = list(scales)
    i = 1
    while i < len(arr):
        cur = arr[i]
        j = i - 1
        while j >= 0 and rank_compare(arr[j], cur) > 0:
            arr[j + 1] = arr[j]
            j -= 1
        arr[j + 1] = cur
        i += 1
    return arr


def top_k(store, k):
    """Select the k most played scales and render ranked rows."""
    ordered = insertion_sort(store.all_scales())
    limit = k
    if limit > len(ordered):
        limit = len(ordered)
    lines = []
    rank = 1
    while rank <= limit:
        scale = ordered[rank - 1]
        lines.append("TOP " + str(rank) + " " + scale.id + " " + str(scale.plays))
        rank += 1
    lines.append("END " + str(limit))
    return limit, lines
