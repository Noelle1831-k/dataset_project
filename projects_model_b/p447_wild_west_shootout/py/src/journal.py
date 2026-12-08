"""Mutation journal with pre-change snapshots and bounded replay."""

from domain import DomainError


class JournalLog:
    """Chronological log of successful mutations and their prior images."""

    def __init__(self, registry, capacity=1200):
        self.registry = registry
        self.capacity = capacity
        self.entries = []

    def record(self, action, snapshot):
        """Append a pre-mutation snapshot, dropping the oldest at capacity."""
        if len(self.entries) >= self.capacity:
            self.entries.pop(0)
        self.entries.append((action, snapshot))

    def size(self):
        """Return the number of replayable mutations."""
        return len(self.entries)

    def rollback(self, steps, registry=None):
        """Replay the snapshot that preceded the last `steps` mutations."""
        target = registry or self.registry
        if steps < 1 or steps > len(self.entries):
            raise DomainError("HISTORY")
        image = self.entries[-steps][1]
        target.restore(image)
        del self.entries[-steps:]
        return len(self.entries)

    def actions(self, limit=8):
        """Return recent action labels for diagnostics or reporting."""
        start = max(0, len(self.entries) - limit)
        return [entry[0] for entry in self.entries[start:]]

    def clear(self):
        """Forget all replayable mutations."""
        self.entries = []
