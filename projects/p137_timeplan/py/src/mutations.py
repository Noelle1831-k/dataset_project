"""State transitions for the TimePlan task bank."""

import history
from store import Task


def add_task(store, task_id, deadline, duration, priority):
    """Create a new task and record the inverse delete action."""
    if store.find(task_id) >= 0:
        return "DUPLICATE"
    task = Task(task_id, deadline, duration, priority)
    if not store.insert(task):
        return "CAPACITY"
    history.record(store, "ADD", task)
    return None


def update_task(store, task_id, deadline, duration, priority):
    """Replace scheduling fields while preserving progress and status."""
    index = store.find(task_id)
    if index < 0:
        return "NOT_FOUND"
    task = store.tasks[index]
    history.record(store, "UPD", task)
    task.deadline = deadline
    task.duration = duration
    task.priority = priority
    return None


def delete_task(store, task_id):
    """Remove a task and retain its complete snapshot for undo."""
    index = store.find(task_id)
    if index < 0:
        return "NOT_FOUND"
    task = store.tasks[index]
    history.record(store, "DEL", task)
    store.erase_at(index)
    return None


def complete_task(store, task_id):
    """Mark a task complete, rejecting duplicate completion."""
    index = store.find(task_id)
    if index < 0:
        return "NOT_FOUND"
    task = store.tasks[index]
    if task.done:
        return "ALREADY_DONE"
    history.record(store, "COMP", task)
    task.done = True
    task.progress = 100
    return None
