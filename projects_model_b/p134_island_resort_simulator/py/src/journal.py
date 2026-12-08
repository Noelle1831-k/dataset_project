"""Immutable-state transaction journal with bounded replay."""


class Journal:
    """A stack of complete resort snapshots."""

    def __init__(self):
        self.snapshots = []

    def reset(self, snapshot):
        """Start a fresh history rooted at a baseline snapshot."""
        self.snapshots = [snapshot]

    def record(self, snapshot):
        """Append a successful mutation checkpoint."""
        self.snapshots.append(snapshot)

    def version(self):
        """Return the currently active snapshot index."""
        return len(self.snapshots) - 1

    def rollback(self, steps):
        """Return the target snapshot and discard all newer checkpoints."""
        if steps < 0 or steps > self.version():
            return None
        target = len(self.snapshots) - 1 - steps
        snapshot = self.snapshots[target]
        self.snapshots = self.snapshots[:target + 1]
        return snapshot

    def history_size(self):
        """Expose the number of retained state versions."""
        return len(self.snapshots)
