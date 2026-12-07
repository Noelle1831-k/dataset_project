"""Indexed task repository, slot conflict lookup and status counters."""
from domain import Task, STATUSES, slots_overlap


class Registry:
    """Ordered id map; insertion order is the canonical fallback order."""

    def __init__(self):
        self.tasks = {}
        self.order = []

    def add(self, task):
        """Insert a task unless its id already exists."""
        if task.id in self.tasks:
            return False
        self.tasks[task.id] = task
        self.order.append(task.id)
        return True

    def get(self, task_id):
        """Look up by id, returning None when absent."""
        return self.tasks.get(task_id)

    def remove(self, task_id):
        """Delete a task and forget its insertion position."""
        if task_id not in self.tasks:
            return False
        del self.tasks[task_id]
        self.order.remove(task_id)
        return True

    def all(self):
        """Return tasks in stable insertion order."""
        return [self.tasks[key] for key in self.order]

    def snapshot(self):
        """Deep-copy the current state for journal storage."""
        return [task.clone() for task in self.all()]

    def restore(self, snapshot):
        """Replace state with detached copies from a snapshot."""
        self.tasks = {}
        self.order = []
        for task in snapshot:
            self.add(task.clone())

    def count_status(self, status):
        """Count tasks currently having the requested derived status."""
        total = 0
        for task in self.all():
            if task.status() == status:
                total += 1
        return total

    def find_conflict(self, task_id, start, end):
        """Find another planned slot overlapping [start, end)."""
        for task in self.all():
            if task.id == task_id or task.length == 0:
                continue
            if task.status() == "planned" and start < task.start + task.length and task.start < end:
                return task
        return None
