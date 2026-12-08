"""Indexed in-memory task repository with aggregate counters."""

from domain import Task


class Registry:
    """Entity repository keyed by numeric task id."""

    def __init__(self):
        self._tasks = {}

    def count(self):
        """Return the number of resident tasks."""
        return len(self._tasks)

    def get(self, task_id):
        """Look up a task without exposing repository storage."""
        return self._tasks.get(task_id)

    def contains(self, task_id):
        """Return whether the id is currently registered."""
        return task_id in self._tasks

    def add(self, task):
        """Insert a task; the caller checks uniqueness first."""
        if task.task_id in self._tasks:
            return False
        self._tasks[task.task_id] = task
        return True

    def replace(self, task):
        """Replace an existing indexed task."""
        self._tasks[task.task_id] = task

    def remove(self, task_id):
        """Delete an id and return the removed entity or None."""
        return self._tasks.pop(task_id, None)

    def all_tasks(self):
        """Return a snapshot list ordered by id for stable aggregation."""
        return [self._tasks[key] for key in sorted(self._tasks)]

    def total_minutes(self):
        """Return the aggregate scheduled duration."""
        total = 0
        for task in self._tasks.values():
            total += task.duration
        return total

    def snapshot(self):
        """Clone every task into an independent journal state."""
        state = {}
        for task in self._tasks.values():
            state[task.task_id] = task.clone()
        return state

    def restore(self, state):
        """Atomically replace repository contents from a journal snapshot."""
        restored = {}
        for task_id, task in state.items():
            restored[int(task_id)] = task.clone()
        self._tasks = restored
