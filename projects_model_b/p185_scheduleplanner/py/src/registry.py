"""Indexed task repository and aggregate counters."""

from domain import Task


class Registry:
    """Stores tasks by id and tracks a monotonically increasing version."""

    def __init__(self):
        self._tasks = {}
        self.version = 0

    def contains(self, task_id):
        """Check whether a task id is present."""
        return task_id in self._tasks

    def get(self, task_id):
        """Return a task or None."""
        return self._tasks.get(task_id)

    def insert(self, task):
        """Insert a new task without recording history."""
        self._tasks[task.task_id] = task

    def replace(self, task):
        """Replace an existing task by its id."""
        self._tasks[task.task_id] = task

    def remove(self, task_id):
        """Delete a task and return it, or None when absent."""
        return self._tasks.pop(task_id, None)

    def all_tasks(self):
        """Return the task collection for read-only consumers."""
        return list(self._tasks.values())

    def count(self):
        """Return the number of live tasks."""
        return len(self._tasks)

    def snapshot(self):
        """Create a restorable copy of tasks and version."""
        return {"version": self.version, "tasks": dict(self._tasks)}

    def restore(self, snapshot):
        """Restore a prior snapshot verbatim."""
        self.version = snapshot["version"]
        self._tasks = dict(snapshot["tasks"])

    def advance(self):
        """Increment the mutation version after a successful write."""
        self.version += 1
        return self.version
