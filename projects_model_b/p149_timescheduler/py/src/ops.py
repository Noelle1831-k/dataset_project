"""Stateful scheduling operations and policy enforcement."""

from domain import Task, status_name
from lexer import CommandError


class OperationEngine:
    """Apply validated mutations while recording rollback checkpoints."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def _checkpoint(self):
        self.journal.remember(self.repository)

    def register(self, task):
        """Insert a new validated task."""
        if self.repository.get(task.task_id) is not None:
            raise CommandError("DUPLICATE")
        self._checkpoint()
        self.repository.add(task)

    def update(self, task_id, field, value):
        """Apply one mutable field and recheck scheduling invariants."""
        task = self.repository.get(task_id)
        if task is None:
            raise CommandError("NOT_FOUND")
        replacement = task.clone()
        if field == "title":
            replacement.title = value
        elif field == "priority":
            replacement.priority = value
        elif field == "duration":
            replacement.duration = value
            if replacement.is_scheduled():
                if replacement.end() > 1440 or self.repository.has_conflict(replacement):
                    raise CommandError("CONFLICT")
        elif field == "status":
            replacement.status = status_name(value)
        else:
            raise CommandError("FIELD")
        self._checkpoint()
        self.repository.put(replacement)

    def schedule(self, task_id, start):
        """Assign a non-overlapping half-open time block."""
        task = self.repository.get(task_id)
        if task is None:
            raise CommandError("NOT_FOUND")
        if task.status == "DONE" or task.is_scheduled():
            raise CommandError("STATE")
        candidate = task.clone()
        candidate.start = start
        if candidate.end() > 1440:
            raise CommandError("RANGE")
        if self.repository.has_conflict(candidate):
            raise CommandError("CONFLICT")
        self._checkpoint()
        self.repository.put(candidate)

    def remove(self, task_id):
        """Delete a live task by identifier."""
        if self.repository.get(task_id) is None:
            raise CommandError("NOT_FOUND")
        self._checkpoint()
        self.repository.remove(task_id)

    def rollback(self, count):
        """Restore the state preceding the last successful mutations."""
        available = self.journal.available()
        if count < 1 or count > 100:
            raise CommandError("RANGE")
        if count > available:
            raise CommandError("NO_HISTORY")
        self.journal.rollback(self.repository, count)
