"""Filtering, window scans and pairwise overlap detection."""

from store import end_of


def intersects(task, start, end):
    return task["start"] < end and end_of(task) > start


def list_window(store, start, end):
    rows = []
    for task in store.all_tasks():
        if intersects(task, start, end):
            rows.append(task)
    rows.sort(key=lambda t: (t["start"], t["id"]))
    return rows


def overlap_pair(a, b):
    return a["start"] < end_of(b) and b["start"] < end_of(a)


def conflict_pairs(store):
    tasks = sorted(store.all_tasks(), key=lambda t: t["id"])
    pairs = []
    i = 0
    while i < len(tasks):
        j = i + 1
        while j < len(tasks):
            if overlap_pair(tasks[i], tasks[j]):
                pairs.append((tasks[i]["id"], tasks[j]["id"]))
            j += 1
        i += 1
    pairs.sort()
    return pairs
