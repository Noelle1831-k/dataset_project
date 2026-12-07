"""Snapshot history used by deterministic rollback."""
import copy
from domain import DomainError


class JournalLog:
    """Bounded stack of pre-mutation registry snapshots."""

    def __init__(self, limit=50):
        self.limit = limit
        self.entries = []

    def record(self, label, state):
        self.entries.append((label, copy.deepcopy(state)))
        if len(self.entries) > self.limit:
            self.entries = self.entries[-self.limit:]

    def size(self):
        return len(self.entries)

    def labels(self):
        return [label for label, _ in self.entries]

    def rollback(self, steps):
        if steps < 1 or steps > 9:
            raise DomainError("BAD_RANGE")
        if not self.entries:
            raise DomainError("EMPTY_JOURNAL")
        if steps > len(self.entries):
            raise DomainError("ROLLBACK_RANGE")
        index = len(self.entries) - steps
        label, state = self.entries[index]
        self.entries = self.entries[:index]
        return label, copy.deepcopy(state)
