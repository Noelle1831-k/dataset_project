"""Undo journal for atomic state-changing snippet operations."""

from lexer import CommandError

JOURNAL_LIMIT = 256


class JournalLog:
    """Stores compact inverse records instead of full catalog snapshots."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self.entries = []
        self.limit = limit

    def record(self, kind, snapshot):
        """Record an inverse operation, retaining only recent history."""
        self.entries.append((kind, snapshot.clone() if snapshot is not None else None))
        if len(self.entries) > self.limit:
            del self.entries[0]

    def size(self):
        """Number of currently replayable mutations."""
        return len(self.entries)

    def can_rollback(self, steps):
        """A rollback is all-or-nothing and requires enough history."""
        return steps >= 1 and steps <= len(self.entries)

    def rollback(self, registry, steps):
        """Replay inverse records newest-first and return the applied count."""
        if not self.can_rollback(steps):
            raise CommandError("EMPTY")
        batch = self.entries[-steps:]
        del self.entries[-steps:]
        for kind, old in reversed(batch):
            if kind == "REGISTER":
                registry.remove(old.id)
            elif kind == "UPDATE":
                registry.replace(old)
            elif kind == "REMOVE":
                registry.restore(old)
        return len(batch)
