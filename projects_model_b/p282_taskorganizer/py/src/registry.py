"""Indexed task repository with lookups, conflict scans and counters."""
from domain import DomainError, Task, overlaps


class Registry:
    """Owns the current task map and provides invariant-aware access."""

    def __init__(self):
        self.tasks = {}

    def add(self, task):
        if task.task_id in self.tasks:
            raise DomainError("DUP")
        self.tasks[task.task_id] = task

    def get(self, task_id):
        task = self.tasks.get(task_id)
        if task is None:
            raise DomainError("NOT_FOUND")
        return task

    def remove(self, task_id):
        task = self.get(task_id)
        del self.tasks[task_id]
        return task

    def find_conflict(self, candidate, exclude=None):
        for task in self.tasks.values():
            if task.task_id == exclude or task.done == 1 or candidate.done == 1:
                continue
            if overlaps(task, candidate):
                return task
        return None

    def clone(self):
        copy = Registry()
        for task in self.tasks.values():
            copy.tasks[task.task_id] = Task(task.task_id, task.pri, task.start, task.dur, task.done)
        return copy

    def counters(self):
        total = 0
        pending = 0
        done = 0
        for task in self.tasks.values():
            total += 1
            if task.done:
                done += 1
            else:
                pending += 1
        return total, pending, done
