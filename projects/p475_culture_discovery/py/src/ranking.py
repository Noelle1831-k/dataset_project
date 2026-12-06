"""Deterministic discovery ranking and multi-key tie-breaking."""

from query import matches, score_entry


def rank_key(entry):
    return (
        -score_entry(entry),
        -entry["quality"],
        -entry["popularity"],
        -entry["visits"],
        entry["id"],
    )


def rank_entries(store, limit, region, kind):
    candidates = []
    for entry in store["items"].values():
        if matches(entry, region, kind, 0):
            candidates.append(entry)
    candidates.sort(key=rank_key)
    if len(candidates) > limit:
        candidates = candidates[:limit]
    return candidates


def rank_row(position, entry):
    return "{} {} {} {} {} {}".format(
        position, entry["id"], entry["title"], entry["region"],
        entry["kind"], score_entry(entry)
    )


def ordered_rank(store, limit, region, kind):
    selected = []
    entries = rank_entries(store, limit, region, kind)
    for index in range(len(entries)):
        selected.append(rank_row(index + 1, entries[index]))
    return selected
