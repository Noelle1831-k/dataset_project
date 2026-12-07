"""Predicate filtering and ranked list projections."""

import ranking

def matches(task, mode):
    if mode == "ALL":
        return True
    if mode == "PENDING":
        return task.status == 0
    if mode == "SCHEDULED":
        return task.status == 1
    if mode == "DONE":
        return task.status == 2
    if mode == "URGENT":
        return task.status != 2 and ranking.pressure(task) <= 100
    return False

def filter_tasks(tasks, mode):
    result = []
    for task in tasks:
        if matches(task, mode):
            result.append(task)
    return result

def list_tasks(store, mode, limit):
    candidates = filter_tasks(store.tasks, mode)
    return ranking.top_tasks(candidates, limit)

def count_status(tasks, status):
    count = 0
    for task in tasks:
        if task.status == status:
            count += 1
    return count
