"""Range scans, listing and predicate matching over the schedule."""

import store


def range_query(st, low, high):
    rows = []
    for task in st.tasks.values():
        if task.start < 0:
            continue
        if task.start >= low and task.start < high:
            rows.append(task)
    rows.sort(key=lambda item: (item.start, item.tid))
    return rows


def by_start(st):
    rows = []
    for task in st.tasks.values():
        if task.start < 0:
            continue
        rows.append(task)
    rows.sort(key=lambda item: (item.start, item.tid))
    return rows


def scheduled_total(st):
    total = 0
    for task in st.tasks.values():
        if task.start >= 0:
            total += 1
    return total


def pending_total(st):
    total = 0
    for task in st.tasks.values():
        if task.start < 0:
            total += 1
    return total


def overlaps_any(st, start, end):
    for task in st.tasks.values():
        if task.start < 0:
            continue
        if start < task.start + task.duration and task.start < end:
            return task
    return None
