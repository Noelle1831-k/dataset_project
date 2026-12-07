"""id-indexed task repository with aggregate counters."""
from domain import CATEGORIES, Task

CAPACITY = 4096


class Registry:
    """Deterministic store of Task objects keyed by identifier."""

    def __init__(self):
        self._items = {}
        self.inserted = 0
        self.removed = 0
        self.completed = 0

    def is_full(self):
        """True when the repository reached its fixed capacity."""
        return len(self._items) >= CAPACITY

    def has(self, tid):
        """Membership probe used by policy checks."""
        return tid in self._items

    def get(self, tid):
        """Return the stored task or None."""
        return self._items.get(tid)

    def add(self, task):
        """Insert a fresh task; False on duplicate or full store."""
        if self.is_full() or task.tid in self._items:
            return False
        self._items[task.tid] = task
        self.inserted += 1
        return True

    def remove(self, tid):
        """Drop a task and return it, or None when absent."""
        task = self._items.pop(tid, None)
        if task is not None:
            self.removed += 1
        return task

    def restore(self, tid, state):
        """Re-apply a captured state, recreating the row if needed."""
        task = self._items.get(tid)
        if task is None:
            task = Task(state[0], state[1], state[2], state[3])
            task.restore(state)
            self._items[tid] = task
            self.inserted += 1
        else:
            task.restore(state)
        return task

    def all(self):
        """Insertion-ordered copy of every stored task."""
        return list(self._items.values())

    def count(self):
        """Current number of tracked tasks."""
        return len(self._items)

    def category_counts(self):
        """Per-category live task counters in fixed category order."""
        counts = {}
        for name in CATEGORIES:
            counts[name] = 0
        for task in self._items.values():
            counts[task.cat] += 1
        return counts

    def open_count(self):
        """Number of unfinished tasks, computed by scanning."""
        total = 0
        for task in self._items.values():
            if task.status == "open":
                total += 1
        return total
