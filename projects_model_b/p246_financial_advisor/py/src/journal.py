"""Transaction history using whole-registry snapshots for safe undo."""


class JournalLog:
    """LIFO journal of pre-mutation registry snapshots."""

    def __init__(self):
        self.entries = []

    def record(self, snapshot):
        """Store a snapshot immediately before a mutation."""
        self.entries.append(snapshot)

    def size(self):
        """Number of undoable mutations."""
        return len(self.entries)

    def is_empty(self):
        """True when there is nothing left to undo."""
        return not self.entries

    def rollback(self, registry, steps):
        """Pop up to `steps` snapshots and restore each one."""
        reverted = 0
        while reverted < steps and self.entries:
            snapshot = self.entries.pop()
            registry.restore(snapshot)
            reverted += 1
        return reverted
