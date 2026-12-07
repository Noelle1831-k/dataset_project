"""Transaction journal with exact backward snapshot replay."""


class JournalLog:
    """Append-only log of reversible mutations against the registry."""

    def __init__(self, registry):
        self.registry = registry
        self.records = []

    def record(self, collection, key, snapshot):
        """Store a shallow copy of the pre-mutation entity (None for creations)."""
        kept = None if snapshot is None else dict(snapshot)
        self.records.append((collection, key, kept))

    def depth(self):
        """Number of replayable records."""
        return len(self.records)

    def rollback(self, requested):
        """Undo up to `requested` records, newest first; return the undo count."""
        undone = 0
        while undone < requested and self.records:
            collection, key, snapshot = self.records.pop()
            self.registry.restore(collection, key, snapshot)
            undone += 1
        return undone
