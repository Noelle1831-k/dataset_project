"""Indexed in-memory task repository with derived aggregate counters."""

from domain import ACTIVE, DONE, PENDING

MAX_TASKS = 1000


class Registry:
    """Ordered task storage with id lookup and status rollups."""

    def __init__(self):
        self.budget = 0
        self.initialized = False
        self.seq = 0
        self.tasks = []

    def reset(self, budget):
        """Replace the whole session with a fresh initialized day."""
        self.budget = budget
        self.initialized = True
        self.seq = 0
        self.tasks = []

    def find(self, tid):
        """Return the live task for an id, or None."""
        for task in self.tasks:
            if task.tid == tid:
                return task
        return None

    def add(self, task):
        """Append a uniquely identified task."""
        self.tasks.append(task)

    def remove(self, task):
        """Remove a live task and return its former vector index."""
        for index, current in enumerate(self.tasks):
            if current is task:
                del self.tasks[index]
                return index
        return -1

    def insert(self, index, task):
        """Restore a task at a stable historical position."""
        if index < 0 or index > len(self.tasks):
            index = len(self.tasks)
        self.tasks.insert(index, task)

    def totals(self):
        """Count statuses and planned/used integer minutes."""
        pending = 0
        active = 0
        done = 0
        planned = 0
        used = 0
        for task in self.tasks:
            if task.status == PENDING:
                pending += 1
            elif task.status == ACTIVE:
                active += 1
            else:
                done += 1
            planned += task.duration
            used += task.progress
        return pending, active, done, planned, used

    def by_status(self, status):
        """Return matching tasks in insertion order."""
        if status is None:
            return list(self.tasks)
        return [task for task in self.tasks if task.status == status]
