"""Indexed task repository and aggregate counters."""

from domain import SCHEDULED, Task, task_from_record


class Repository:
    """Mutable task storage with an integrated availability window."""

    def __init__(self):
        self.tasks = {}
        self.window_begin = 0
        self.window_end = 10080

    def add(self, task):
        """Insert a task that has already passed duplicate and bound checks."""
        self.tasks[task.id] = task

    def get(self, task_id):
        return self.tasks.get(task_id)

    def contains(self, task_id):
        return task_id in self.tasks

    def remove(self, task_id):
        return self.tasks.pop(task_id, None)

    def all_tasks(self):
        return list(self.tasks.values())

    def replace(self, task):
        self.tasks[task.id] = task

    def reservations(self, exclude_id=None):
        """Project scheduled tasks into (start, duration) collision intervals."""
        result = []
        for task in self.tasks.values():
            if task.status == SCHEDULED and task.id != exclude_id:
                result.append((task.start, task.dur))
        return result

    def snapshot(self):
        """Return a detached, replay-safe view of the complete engine state."""
        return {
            "window": (self.window_begin, self.window_end),
            "tasks": [task.to_record() for task in self.tasks.values()],
        }

    def restore(self, snapshot):
        """Replace all tasks and the window from a journal snapshot."""
        self.window_begin, self.window_end = snapshot["window"]
        self.tasks = {record[0]: task_from_record(record) for record in snapshot["tasks"]}

    def counts(self):
        scheduled = sum(1 for task in self.tasks.values() if task.scheduled)
        return len(self.tasks), scheduled
