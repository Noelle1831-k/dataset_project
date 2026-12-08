"""Predicate filtering and deterministic multi-key top-K selection."""
from typing import List


def matches(task, status: str, min_priority: int, max_priority: int) -> bool:
    """Apply status and inclusive priority predicates."""
    if status != "ALL" and task.status() != status:
        return False
    return min_priority <= task.priority <= max_priority


def rank_key(task):
    """Priority descending, progress descending, then identifier ascending."""
    return (-task.priority, -task.progress_bps(), task.task_id)


def filter_tasks(tasks, status: str, min_priority: int,
                 max_priority: int, limit: int) -> List:
    """Scan, rank, and truncate the matching task set."""
    selected = []
    for task in tasks:
        if matches(task, status, min_priority, max_priority):
            selected.append(task)
    selected.sort(key=rank_key)
    if len(selected) > limit:
        del selected[limit:]
    return selected
