"""Predicate filtering, multi-key ordering and top-K leaderboard selection."""
from domain import is_late


def sort_key(task):
    """Canonical rank key: score desc, prio desc, due asc, id asc."""
    return (-task.score(), -task.prio, task.due, task.tid)


def filter_tasks(tasks, status, prio_min, due_max):
    """Apply optional predicates, then return rows in ranked order."""
    out = []
    for task in tasks:
        if status is not None and task.status != status:
            continue
        if prio_min is not None and task.prio < prio_min:
            continue
        if due_max is not None and task.due > due_max:
            continue
        out.append(task)
    out.sort(key=sort_key)
    return out


def leaderboard(tasks, k):
    """Top-k tasks by the canonical rank key."""
    return sorted(tasks, key=sort_key)[:k]


def late_tasks(tasks, tick):
    """Tasks whose deadline has passed while still unfinished."""
    return [task for task in tasks if is_late(task, tick)]
