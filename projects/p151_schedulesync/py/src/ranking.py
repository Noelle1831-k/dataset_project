"""Deterministic multi-key priority ranking."""


def rank_key(task):
    return (-task.priority, task.start, -task.duration, task.ident)


def ordered_tasks(tasks):
    return sorted(tasks, key=rank_key)


def top_tasks(tasks, limit):
    ordered = ordered_tasks(tasks)
    if limit > len(ordered):
        limit = len(ordered)
    return ordered[:limit]


def numbered_tasks(tasks, limit):
    selected = top_tasks(tasks, limit)
    rows = []
    position = 0
    for task in selected:
        position += 1
        rows.append((position, task))
    return rows


def ranking(store, limit):
    rows = numbered_tasks(store.all_tasks(), limit)
    lines = ["RANK %d" % len(rows)]
    for position, task in rows:
        lines.append("ITEM %d %d %d %d" % (
            position, task.ident, task.priority, task.start))
    return lines
