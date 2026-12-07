"""Transaction journal with snapshot recording and rollback replay."""


class JournalLog:
    """A bounded history of pre-mutation repository snapshots."""

    def __init__(self, capacity=1000):
        self.entries = []
        self.capacity = capacity

    def record(self, snapshot):
        """Store one snapshot immediately before a successful mutation."""
        self.entries.append(snapshot)
        if len(self.entries) > self.capacity:
            del self.entries[0]
        return len(self.entries)

    def rollback(self, registry, steps):
        """Restore the state preceding the last `steps` mutations."""
        if steps < 1 or steps > len(self.entries):
            return "EMPTY"
        target = self.entries[-steps]
        del self.entries[-steps:]
        registry.restore(target)
        return None

    def size(self):
        """Current number of replayable mutations."""
        return len(self.entries)
