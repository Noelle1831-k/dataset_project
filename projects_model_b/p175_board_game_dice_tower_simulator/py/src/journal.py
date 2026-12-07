"""Append-only transaction journal and rollback cursor."""


class JournalLog:
    """Keep committed roll checkpoints in execution order."""

    def __init__(self):
        self.entries = []

    def clear(self):
        """Discard all checkpoints after a session reset."""
        self.entries = []

    def record(self, roll):
        """Commit one immutable checkpoint to the journal."""
        self.entries.append(dict(roll))

    def undo(self):
        """Remove and return the most recent checkpoint, or None."""
        if not self.entries:
            return None
        return self.entries.pop()

    def depth(self):
        """Return the number of reversible transactions."""
        return len(self.entries)

    def last(self):
        """Return the newest checkpoint without modifying the journal."""
        return self.entries[-1] if self.entries else None

    def replay(self, registry):
        """Rebuild registry aggregates by replaying committed checkpoints."""
        registry.seed = registry.config["seed"]
        registry.rolls = []
        registry.scores = [0 for _ in range(registry.config["players"])]
        for entry in self.entries:
            registry.add_roll(dict(entry))
