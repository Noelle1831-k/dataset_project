"""Indexed in-memory task repository and aggregate counters."""

from domain import clone_task, score_of, STATUS_DONE


class Registry:
    """Dictionary-backed task store with small aggregate helpers."""

    def __init__(self):
        self.tasks = {}

    def add(self, task):
        """Insert a task unless its canonical id already exists."""
        if task.id in self.tasks:
            return False
        self.tasks[task.id] = task
        return True

    def find(self, task_id):
        """Look up one task by its canonical identifier."""
        return self.tasks.get(task_id)

    def remove(self, task_id):
        """Remove and return a task, or None when absent."""
        return self.tasks.pop(task_id, None)

    def snapshot(self):
        """Capture an independent task map for journal rollback."""
        return {key: clone_task(value) for key, value in self.tasks.items()}

    def restore(self, snapshot):
        """Replace current state with a previously captured snapshot."""
        self.tasks = {key: clone_task(value) for key, value in snapshot.items()}

    def all_tasks(self):
        """Return tasks in insertion order; callers apply final sorting."""
        return list(self.tasks.values())

    def size(self):
        """Return the live entity count."""
        return len(self.tasks)

    def done_count(self):
        """Count entities whose status is DONE."""
        total = 0
        for task in self.tasks.values():
            if task.status == STATUS_DONE:
                total += 1
        return total

    def total_duration(self):
        """Sum allocated minutes across all live tasks."""
        total = 0
        for task in self.tasks.values():
            total += task.duration
        return total

    def total_score(self):
        """Sum exact productivity scores for report calculations."""
        total = 0
        for task in self.tasks.values():
            total += score_of(task)
        return total
