"""Mutation journal, detached snapshots and bounded rollback replay."""

from lexer import CommandError

JOURNAL_LIMIT = 1000


class JournalLog:
    """Stores pre-mutation snapshots in chronological order."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self.snapshots = []
        self.limit = limit

    def record(self, registry):
        """Record the state before a mutation, discarding the oldest overflow."""
        if len(self.snapshots) >= self.limit:
            self.snapshots.pop(0)
        self.snapshots.append(registry.snapshot())

    def depth(self):
        """Return the number of rollback steps currently available."""
        return len(self.snapshots)

    def rollback(self, registry, steps):
        """Restore a previous state and permanently trim the replayed entries."""
        if steps < 1 or steps > len(self.snapshots):
            raise CommandError("RANGE")
        index = len(self.snapshots) - steps
        registry.restore(self.snapshots[index])
        del self.snapshots[index:]
        employees, tasks, _ = registry.counts()
        return [f"OK ROLLBACK steps={steps} employees={employees} tasks={tasks} depth={len(self.snapshots)}"]
