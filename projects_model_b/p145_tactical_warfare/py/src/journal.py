"""Snapshot journal used for exact, multi-step tactical rollback."""


class JournalLog:
    """A bounded stack of pre-mutation registry snapshots."""

    def __init__(self, capacity=256):
        self.capacity = capacity
        self.entries = []

    def reset(self):
        self.entries = []

    def count(self):
        return len(self.entries)

    def record(self, registry):
        if len(self.entries) >= self.capacity:
            self.entries.pop(0)
        self.entries.append(registry.snapshot())

    def rollback(self, registry, steps):
        """Restore the snapshot preceding the last `steps` mutations."""
        if steps < 1 or steps > len(self.entries):
            return False
        snapshot = self.entries[-steps]
        registry.restore(snapshot)
        del self.entries[-steps:]
        return True
