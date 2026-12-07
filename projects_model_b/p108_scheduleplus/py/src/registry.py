"""Indexed task repository with lookup helpers and aggregate counters."""

from domain import clone_task, rank_key


class Registry:
    """Holds live tasks keyed by identifier; iteration order is always by id."""

    def __init__(self):
        self._items = {}

    def insert(self, task):
        """Store a task; callers guarantee identifier uniqueness."""
        self._items[task.tid] = task
        return task

    def get(self, tid):
        return self._items.get(tid)

    def has(self, tid):
        return tid in self._items

    def remove(self, tid):
        return self._items.pop(tid)

    def count(self):
        return len(self._items)

    def tasks(self):
        """Return every task in ascending identifier order."""
        return [self._items[key] for key in sorted(self._items)]

    def ranked(self):
        """Return tasks in planning order: priority desc, duration asc, id asc."""
        return sorted(self.tasks(), key=rank_key)

    def export(self):
        """Produce a detached snapshot safe for journal storage."""
        return {key: clone_task(task) for key, task in self._items.items()}

    def load(self, snapshot):
        """Replace live state with a detached copy of a snapshot."""
        self._items = {key: clone_task(task) for key, task in snapshot.items()}

    def totals(self):
        """Aggregate planned minutes and the wall span covered by tasks."""
        if not self._items:
            return 0, 0
        planned = sum(task.dur for task in self._items.values())
        first = min(task.start for task in self._items.values())
        last = max(task.start + task.dur for task in self._items.values())
        return planned, last - first
