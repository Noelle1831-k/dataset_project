"""Indexed task repository with detached snapshot support."""

from domain import MAX_TASKS, task_to_dict, task_from_dict, is_alerting


class TaskRegistry:
    """A dictionary-backed repository preserving simple task aggregates."""

    def __init__(self):
        self._tasks = {}

    def count(self):
        return len(self._tasks)

    def has(self, task_id):
        return task_id in self._tasks

    def get(self, task_id):
        return self._tasks.get(task_id)

    def add(self, task):
        """Insert a task, rejecting duplicates or capacity overflow."""
        if task.id in self._tasks or len(self._tasks) >= MAX_TASKS:
            return False
        self._tasks[task.id] = task
        return True

    def remove(self, task_id):
        """Delete a task and report whether it was present."""
        if task_id not in self._tasks:
            return False
        del self._tasks[task_id]
        return True

    def all_tasks(self):
        """Return every task in insertion order for stable scans."""
        return list(self._tasks.values())

    def active_count(self):
        total = 0
        for task in self._tasks.values():
            if task.running:
                total += 1
        return total

    def alert_count(self):
        total = 0
        for task in self._tasks.values():
            if is_alerting(task):
                total += 1
        return total

    def snapshot(self):
        """Capture all mutable fields for a journal entry."""
        return [task_to_dict(task) for task in self._tasks.values()]

    def restore(self, snapshot):
        """Replace the repository contents from a detached snapshot."""
        self._tasks = {}
        for data in snapshot:
            task = task_from_dict(data)
            self._tasks[task.id] = task
