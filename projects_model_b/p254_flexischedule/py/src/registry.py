"""Indexed task repository and recomputed aggregate counters."""

from domain import Task


class Repository:
    """Primary id-indexed store; ordered views are derived on demand."""

    def __init__(self):
        self.items = {}

    def has(self, task_id):
        return task_id in self.items

    def get(self, task_id):
        return self.items.get(task_id)

    def add(self, task):
        self.items[task.id] = task

    def replace(self, task):
        self.items[task.id] = task

    def remove(self, task_id):
        return self.items.pop(task_id, None)

    def all_tasks(self):
        """Stable id order for reports, snapshots and non-ranked summaries."""
        return [self.items[key] for key in sorted(self.items)]

    def active_tasks(self):
        return [task for task in self.all_tasks() if task.status == "ACTIVE"]

    def counts(self):
        tasks = self.all_tasks()
        active = sum(1 for task in tasks if task.status == "ACTIVE")
        return len(tasks), active, len(tasks) - active

    def occupied_minutes(self):
        return sum(task.duration for task in self.active_tasks())

    def snapshot(self):
        """Capture a deep, ordered copy suitable for journal replay."""
        return [task.to_dict() for task in self.all_tasks()]

    def restore(self, snapshot):
        """Replace all entities with the supplied journal snapshot."""
        self.items = {data["id"]: Task.from_dict(data) for data in snapshot}

    def size(self):
        return len(self.items)
