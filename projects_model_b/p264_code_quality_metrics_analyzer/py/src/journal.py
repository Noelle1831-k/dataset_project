"""Snapshot journal used for deterministic multi-step rollback."""
from typing import Optional

from domain import Project, clone_project


class JournalLog:
    """A stack of immutable repository snapshots."""

    def __init__(self) -> None:
        self._snapshots: list[list[Project]] = []

    def record(self, projects: list[Project]) -> None:
        """Capture the pre-mutation state before a committed change."""
        self._snapshots.append([clone_project(project) for project in projects])

    def undo(self, steps: int) -> tuple[Optional[list[Project]], int]:
        """Unwind up to `steps` entries and return the oldest restored state."""
        if steps <= 0 or not self._snapshots:
            return None, 0
        applied = min(steps, len(self._snapshots))
        restore: Optional[list[Project]] = None
        for _ in range(applied):
            restore = self._snapshots.pop()
        return restore, applied

    def depth(self) -> int:
        """Number of currently available rollback snapshots."""
        return len(self._snapshots)
