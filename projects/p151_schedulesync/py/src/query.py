"""Interval overlap filtering and deterministic listing."""


def overlaps(task, begin, end):
    if begin >= end:
        return False
    return task.start < end and task.finish() > begin


def select_tasks(store, begin, end, min_priority=None):
    chosen = []
    for task in store.all_tasks():
        if not overlaps(task, begin, end):
            continue
        if min_priority is not None and task.priority < min_priority:
            continue
        chosen.append(task)
    chosen.sort(key=lambda task: (task.start, task.ident))
    return chosen


def query(store, begin, end, min_priority):
    rows = select_tasks(store, begin, end, min_priority)
    lines = ["RESULT %d" % len(rows)]
    for task in rows:
        lines.append("TASK %d %s %d %d %d %s" % (
            task.ident, task.title, task.priority,
            task.start, task.duration, task.tag))
    return lines
