"""Deterministic multi-key ranking and top-K selection."""

def pressure(task):
    slack = task.deadline - task.duration
    if slack < 0:
        return 0
    return slack

def rank_key(task):
    return (-task.priority, task.deadline, task.duration, task.tid)

def sort_tasks(tasks):
    return sorted(tasks, key=rank_key)

def top_tasks(tasks, limit):
    if limit <= 0:
        return []
    ordered = sort_tasks(tasks)
    return ordered[:limit]

def compare_tasks(left, right):
    if left.priority != right.priority:
        return -1 if left.priority > right.priority else 1
    if left.deadline != right.deadline:
        return -1 if left.deadline < right.deadline else 1
    if left.duration != right.duration:
        return -1 if left.duration < right.duration else 1
    if left.tid != right.tid:
        return -1 if left.tid < right.tid else 1
    return 0
