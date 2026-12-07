"""State-changing task operations and scheduling transitions."""

from store import Task, MAX_TASKS
import ranking

def add_task(store, tid, name, priority, duration, deadline):
    if store.find(tid) is not None:
        return "EXISTS"
    if store.size() >= MAX_TASKS:
        return "ARG"
    task = Task(tid, name, priority, duration, deadline)
    if not store.add(task):
        return "ARG"
    return None

def update_task(store, tid, priority, duration, deadline):
    task = store.find(tid)
    if task is None:
        return "MISSING"
    if task.status == 2:
        return "STATE"
    task.priority = priority
    task.duration = duration
    task.deadline = deadline
    task.status = 0
    task.start = 0
    task.finish = 0
    return None

def done_task(store, tid, actual):
    task = store.find(tid)
    if task is None:
        return "MISSING"
    if task.status == 2:
        return "STATE"
    was_scheduled = task.status == 1
    task.status = 2
    if was_scheduled:
        task.finish = task.start + actual
    else:
        task.finish = actual
    return None

def delete_task(store, tid):
    if not store.remove(tid):
        return "MISSING"
    return None

def schedule_tasks(store, start):
    pending = [task for task in store.tasks if task.status == 0]
    pending = ranking.sort_tasks(pending)
    cursor = start
    slots = []
    missed = 0
    for task in pending:
        finish = cursor + task.duration
        if finish <= task.deadline:
            task.status = 1
            task.start = cursor
            task.finish = finish
            cursor = finish
            slots.append(task)
        else:
            missed += 1
    return slots, missed, cursor
