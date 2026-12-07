"""Append-only mutation journal and snapshot extraction."""
from dataclasses import dataclass


@dataclass
class JournalEntry:
    """One reversible mutation with optional before/after snapshots."""

    ident: str
    op: str
    before: object
    after: object


class JournalLog:
    """Bounded-history log used by ROLLBACK; no wall-clock information."""

    def __init__(self, capacity=1000):
        self.entries = []
        self.capacity = capacity

    def depth(self):
        """Return how many mutations remain reversible."""
        return len(self.entries)

    def record(self, ident, op, before, after):
        """Append one successful state transition, pruning oldest overflow."""
        self.entries.append(JournalEntry(ident, op, before, after))
        if len(self.entries) > self.capacity:
            del self.entries[0]

    def take(self, steps):
        """Detach the newest N entries in original chronological order."""
        batch = self.entries[-steps:]
        self.entries = self.entries[:-steps]
        return batch
