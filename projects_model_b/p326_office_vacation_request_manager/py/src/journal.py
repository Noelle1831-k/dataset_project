"""Bounded transaction snapshots and state replay."""

from __future__ import annotations

from domain import DomainError

MAX_SNAPSHOTS = 24


class JournalLog:
    """Stores pre-mutation registry snapshots for deterministic undo."""

    def __init__(self, limit: int = MAX_SNAPSHOTS) -> None:
        self.limit = limit
        self.entries = []

    def record(self, registry) -> None:
        """Capture the state immediately before a successful mutation."""
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        self.entries.append(registry.clone_state())

    def rollback(self, steps: int, registry) -> int:
        """Restore an older snapshot and return the remaining journal size."""
        if steps > len(self.entries):
            raise DomainError("EMPTY")
        snapshot = self.entries[-steps]
        del self.entries[-steps:]
        registry.restore_state(snapshot)
        return len(self.entries)

    def size(self) -> int:
        """Expose the current number of undo points."""
        return len(self.entries)
