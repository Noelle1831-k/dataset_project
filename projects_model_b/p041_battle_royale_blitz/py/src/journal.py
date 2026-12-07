"""Snapshot history and deterministic rollback replay."""


class Journal:
    """Bounded stack of complete match snapshots."""

    LIMIT = 256

    def __init__(self):
        self.snapshots = []

    def clear(self):
        self.snapshots = []

    def record(self, snapshot):
        self.snapshots.append(snapshot)
        if len(self.snapshots) > self.LIMIT:
            self.snapshots.pop(0)

    def count(self):
        return len(self.snapshots)

    def rewind(self, steps):
        """Pop `steps` mutations and return the state before the earliest."""
        if not self.snapshots:
            return None
        if steps < 1 or steps > len(self.snapshots):
            return None
        index = len(self.snapshots) - steps
        state = self.snapshots[index]
        self.snapshots = self.snapshots[:index]
        return state
