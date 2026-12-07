"""Transaction journal: ordered snapshots, bounded depth and replay."""

MAX_DEPTH = 256


class Journal:
    """Records the state immediately before each successful mutation."""

    def __init__(self, registry):
        self.registry = registry
        self.snapshots = []
        self.labels = []

    def capture(self, label):
        """Store a pre-mutation snapshot and its transaction label."""
        if len(self.snapshots) >= MAX_DEPTH:
            self.snapshots.pop(0)
            self.labels.pop(0)
        self.snapshots.append(self.registry.snapshot())
        self.labels.append(label)

    def depth(self):
        return len(self.snapshots)

    def rollback(self, steps):
        """Restore the state before the n-th most recent mutation."""
        if steps < 1 or steps > len(self.snapshots):
            return False, self.depth()
        target = len(self.snapshots) - steps
        state = self.snapshots[target]
        del self.snapshots[target:]
        del self.labels[target:]
        self.registry.restore(state)
        return True, self.depth()

    def recent_labels(self, limit=3):
        """Return the newest labels without consuming them."""
        start = max(0, len(self.labels) - limit)
        return [self.labels[index] for index in range(start, len(self.labels))]
