"""Filtering, range scans and greedy conflict-free placement."""

import store


def priority_order(task):
    return (-task["priority"], task["id"])


def filter_tasks(db, min_priority):
    picked = []
    for task in store.all_tasks(db):
        if task["priority"] >= min_priority:
            picked.append(task)
    picked.sort(key=priority_order)
    return picked


def schedule_order(task):
    return (-task["priority"], task["slot"], task["id"])


def plan(db):
    ordered = store.all_tasks(db)
    ordered.sort(key=schedule_order)
    items = []
    cursor = 0
    for task in ordered:
        start = cursor if cursor > task["slot"] else task["slot"]
        end = start + task["duration"]
        items.append((task["id"], start, end))
        cursor = end
    return items, cursor


def overlapping(left, right):
    left_end = left["slot"] + left["duration"]
    right_end = right["slot"] + right["duration"]
    if left["slot"] < right_end and right["slot"] < left_end:
        return True
    return False


def overlap_pairs(db):
    tasks = store.all_tasks(db)
    total = 0
    i = 0
    while i < len(tasks):
        j = i + 1
        while j < len(tasks):
            if overlapping(tasks[i], tasks[j]):
                total += 1
            j += 1
        i += 1
    return total
