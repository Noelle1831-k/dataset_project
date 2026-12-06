"""Deterministic multi-key ranking for archived search results."""


def comes_before(left, right):
    """Order by score descending, then by note id ascending."""
    if left["score"] > right["score"]:
        return True
    if left["score"] < right["score"]:
        return False
    return left["id"] < right["id"]


def rank_matches(notes):
    """Insertion-sort matches without perturbing the caller's collection."""
    ordered = list(notes)
    i = 1
    while i < len(ordered):
        key = ordered[i]
        j = i - 1
        while j >= 0 and comes_before(key, ordered[j]):
            ordered[j + 1] = ordered[j]
            j -= 1
        ordered[j + 1] = key
        i += 1
    return ordered
