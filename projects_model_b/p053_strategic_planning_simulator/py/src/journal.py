"""Append-only transaction journal used for deterministic rollback replay."""
from dataclasses import dataclass


@dataclass
class Transaction:
    """A compact inverse record for one successful ACT command."""

    pid: str
    progress_before: int
    spent_before: int
    budget_before: int
    turn_before: int
    amount: int


class JournalLog:
    """LIFO history; replay restores values without recomputing policies."""

    def __init__(self):
        self._entries = []

    def record(self, transaction):
        self._entries.append(transaction)

    def depth(self):
        return len(self._entries)

    def pop_last(self):
        """Remove and return the newest transaction, or None when empty."""
        if not self._entries:
            return None
        return self._entries.pop()

    def clear(self):
        self._entries = []

    def snapshot_ids(self, count):
        """Expose the newest IDs for diagnostics without mutating history."""
        if count < 0:
            count = 0
        return [entry.pid for entry in self._entries[-count:]]
