"""Deterministic multi-key ordering and top-K ranking."""

from functools import cmp_to_key


def rank_key(entry):
    return (-entry.size, entry.name, entry.eid)


def compare(left, right):
    if left.size != right.size:
        return -1 if left.size > right.size else 1
    if left.name != right.name:
        return -1 if left.name < right.name else 1
    if left.eid != right.eid:
        return -1 if left.eid < right.eid else 1
    return 0


def sort_entries(rows):
    return sorted(rows, key=cmp_to_key(compare))


def top_entries(store, k):
    rows = sort_entries(store.live())
    if k >= len(rows):
        return rows
    return rows[:k]


def top_rows(store, k):
    picked = top_entries(store, k)
    lines = ["OK %d" % len(picked)]
    for index in range(len(picked)):
        entry = picked[index]
        rank = index + 1
        lines.append("%d %d %s %d %s" % (rank, entry.eid, entry.name,
                                         entry.size, entry.folder))
    return lines
