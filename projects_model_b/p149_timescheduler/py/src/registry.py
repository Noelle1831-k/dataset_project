"""Indexed task repository and deterministic aggregate counters."""

from domain import task_conflicts


class Registry:
    """Dictionary-backed task store with a stable insertion order."""

    def __init__(self):
        self.items = {}

    def add(self, task):
        """Insert a task, rejecting duplicate identifiers."""
        if task.task_id in self.items:
            raise ValueError("duplicate")
        self.items[task.task_id] = task

    def get(self, task_id):
        """Look up a task or return None without throwing."""
        return self.items.get(task_id)

    def put(self, task):
        """Replace an existing entity after validation."""
        self.items[task.task_id] = task

    def remove(self, task_id):
        """Remove and return one entity, or None when absent."""
        return self.items.pop(task_id, None)

    def all_tasks(self):
        """Return entity objects in insertion order."""
        return list(self.items.values())

    def count(self):
        """Number of live entities."""
        return len(self.items)

    def snapshot(self):
        """Detached clone map used by the journal."""
        return {key: task.clone() for key, task in self.items.items()}

    def restore(self, snapshot):
        """Replace all entities with a previously captured snapshot."""
        self.items = {key: task.clone() for key, task in snapshot.items()}

    def has_conflict(self, task, floor=0, ceiling=1440):
        """Detect an overlapping scheduled block in a day boundary."""
        if task.start < floor or task.start + task.duration > ceiling:
            return True
        for other in self.items.values():
            if other.task_id != task.task_id and task_conflicts(task, other):
                return True
        return False

    def scheduled_count(self):
        """Count entities that own a scheduled interval."""
        total = 0
        for task in self.items.values():
            if task.is_scheduled():
                total += 1
        return total

    def scheduled_minutes(self):
        """Sum durations of scheduled entities."""
        total = 0
        for task in self.items.values():
            if task.is_scheduled():
                total += task.duration
        return total
