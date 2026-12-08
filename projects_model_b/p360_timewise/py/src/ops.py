"""Stateful task mutations, policy checks, and threshold transitions."""
from typing import List
from domain import Task
from lexer import CommandError


class OperationEngine:
    """Coordinates registry writes with journal checkpoints."""

    def __init__(self, registry, journal) -> None:
        self.registry = registry
        self.journal = journal

    def register(self, task_id: str, title: str, priority: int, estimate: int) -> List[str]:
        """Create a fresh OPEN task."""
        snapshot = self.registry.snapshot()
        task = Task(task_id, title, priority, estimate)
        if not self.registry.add(task):
            raise CommandError("EXISTS")
        self.journal.record(snapshot, "REGISTER")
        return [f"OK REGISTER id={task_id} status={task.status()} "
                f"progress_bps={task.progress_bps()} remaining={task.remaining()}"]

    def update(self, task_id: str, priority: int, estimate: int) -> List[str]:
        """Replan priority and estimate, deriving a new lifecycle state."""
        task = self.registry.get(task_id)
        if task is None:
            raise CommandError("NOT_FOUND")
        snapshot = self.registry.snapshot()
        task.replan(priority, estimate)
        self.journal.record(snapshot, "UPDATE")
        return [f"OK UPDATE id={task_id} priority={priority} estimate={estimate} "
                f"progress_bps={task.progress_bps()} status={task.status()}"]

    def progress(self, task_id: str, minutes: int) -> List[str]:
        """Apply exact work minutes and cross completion thresholds."""
        task = self.registry.get(task_id)
        if task is None:
            raise CommandError("NOT_FOUND")
        snapshot = self.registry.snapshot()
        task.add_work(minutes)
        self.journal.record(snapshot, "PROGRESS")
        return [f"OK PROGRESS id={task_id} status={task.status()} "
                f"progress_bps={task.progress_bps()} remaining={task.remaining()}"]

    def remove(self, task_id: str) -> List[str]:
        """Delete an existing task while preserving rollback material."""
        if self.registry.get(task_id) is None:
            raise CommandError("NOT_FOUND")
        snapshot = self.registry.snapshot()
        self.registry.remove(task_id)
        self.journal.record(snapshot, "REMOVE")
        return [f"OK REMOVE id={task_id}"]

    def rollback(self, amount: int) -> List[str]:
        """Undo a suffix of successful mutations."""
        undone, remaining = self.journal.rollback(amount, self.registry)
        return [f"OK ROLLBACK n={undone} remaining_history={remaining}"]
