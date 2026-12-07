"""Indexed in-memory task repository with snapshot-safe replacement."""

from domain import clone_tasks


class TaskRegistry:
    """Map task ids to entities while preserving insertion-independent lookup."""

    def __init__(self):
        self._tasks = {}

    def contains(self, task_id):
        return task_id in self._tasks

    def add(self, task):
        if task.task_id in self._tasks:
            return False
        self._tasks[task.task_id] = task
        return True

    def get(self, task_id):
        return self._tasks.get(task_id)

    def replace(self, task):
        if task.task_id not in self._tasks:
            return False
        self._tasks[task.task_id] = task
        return True

    def remove(self, task_id):
        if task_id not in self._tasks:
            return False
        del self._tasks[task_id]
        return True

    def all(self):
        return list(self._tasks.values())

    def count(self):
        return len(self._tasks)

    def snapshot(self):
        return clone_tasks(self._tasks.values())

    def restore(self, tasks):
        self._tasks = {}
        for task in tasks:
            self._tasks[task.task_id] = task
        return len(self._tasks)
