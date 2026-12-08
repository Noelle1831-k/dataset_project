"""Indexed in-memory task repository."""
from domain import clone_task, valid_atom


class Registry:
    """Map-backed task store with journal-friendly snapshots."""

    def __init__(self):
        self.tasks = {}

    def add(self, task):
        """Insert a fresh task; reject duplicate identifiers."""
        if task.id in self.tasks:
            return False
        self.tasks[task.id] = clone_task(task)
        return True

    def replace(self, task):
        """Replace an existing task atomically."""
        if task.id not in self.tasks:
            return False
        self.tasks[task.id] = clone_task(task)
        return True

    def get(self, ident):
        """Return the live task or None."""
        return self.tasks.get(ident)

    def remove(self, ident):
        """Delete a task by identifier."""
        if ident not in self.tasks:
            return False
        del self.tasks[ident]
        return True

    def snapshot(self):
        """Copy the whole repository for rollback storage."""
        return [clone_task(task) for task in self.tasks.values()]

    def restore(self, snapshot):
        """Replace state from a previously captured snapshot."""
        self.tasks = {}
        for task in snapshot:
            self.tasks[task.id] = clone_task(task)

    def all_tasks(self):
        """Return independent copies in id order."""
        return [clone_task(self.tasks[key]) for key in sorted(self.tasks)]

    def count(self):
        """Registered entity count."""
        return len(self.tasks)

    def valid_ident(self, ident):
        """Check the identifier alphabet once at the boundary."""
        return valid_atom(ident, 16)
