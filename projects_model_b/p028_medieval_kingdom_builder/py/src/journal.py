"""Transaction journal: full state snapshots and deterministic rollback."""

import copy

from domain import JOURNAL_LIMIT


class JournalLog:
    """Bounded LIFO history of pre-mutation kingdom snapshots."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self.limit = limit
        self.entries = []

    def record(self, kingdom):
        """Snapshot the kingdom before a mutation, discarding the oldest entry."""
        self.entries.append(copy.deepcopy(kingdom))
        if len(self.entries) > self.limit:
            del self.entries[0]

    def size(self):
        """Number of retained snapshots."""
        return len(self.entries)

    def restore(self, steps):
        """Pop `steps` snapshots and return the state to restore, or None."""
        if steps < 1 or steps > len(self.entries):
            return None
        target = self.entries[-steps]
        del self.entries[-steps:]
        return copy.deepcopy(target)

    def clear(self):
        """Drop all retained history."""
        self.entries = []
