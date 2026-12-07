"""Indexed task repository with incremental aggregate counters."""
from domain import Task


class Registry:
    """Primary key store plus priority/tag/duration aggregates."""

    def __init__(self):
        self._tasks = {}
        self._total_dur = 0
        self._pri_counts = {pri: 0 for pri in range(1, 6)}
        self._tag_counts = {}

    def size(self):
        return len(self._tasks)

    def has(self, tid):
        return tid in self._tasks

    def get(self, tid):
        return self._tasks.get(tid)

    def insert(self, task):
        """Insert a validated task and update every aggregate counter."""
        if task.tid in self._tasks:
            return False
        self._tasks[task.tid] = task
        self._total_dur += task.dur
        self._pri_counts[task.pri] += 1
        self._tag_counts[task.tag] = self._tag_counts.get(task.tag, 0) + 1
        return True

    def replace(self, task):
        """Replace an existing task, adjusting only the changed aggregates."""
        old = self._tasks.get(task.tid)
        if old is None:
            return False
        self._total_dur += task.dur - old.dur
        self._pri_counts[old.pri] -= 1
        self._pri_counts[task.pri] += 1
        self._tag_counts[old.tag] -= 1
        if self._tag_counts[old.tag] == 0:
            del self._tag_counts[old.tag]
        self._tag_counts[task.tag] = self._tag_counts.get(task.tag, 0) + 1
        self._tasks[task.tid] = task
        return True

    def delete(self, tid):
        """Remove a task by id, returning the removed record or None."""
        task = self._tasks.pop(tid, None)
        if task is None:
            return None
        self._total_dur -= task.dur
        self._pri_counts[task.pri] -= 1
        self._tag_counts[task.tag] -= 1
        if self._tag_counts[task.tag] == 0:
            del self._tag_counts[task.tag]
        return task

    def all_tasks(self):
        return list(self._tasks.values())

    def total_duration(self):
        return self._total_dur

    def pri_counts(self):
        return dict(self._pri_counts)

    def tag_counts(self):
        return dict(self._tag_counts)

    def snapshot(self):
        """Deep copy every record so journal entries are independent."""
        return [task.clone() for task in self._tasks.values()]

    def restore(self, tasks):
        """Reset the registry to a previously captured task list."""
        self._tasks = {}
        self._total_dur = 0
        self._pri_counts = {pri: 0 for pri in range(1, 6)}
        self._tag_counts = {}
        for task in tasks:
            self.insert(task.clone())
        return self.size()
