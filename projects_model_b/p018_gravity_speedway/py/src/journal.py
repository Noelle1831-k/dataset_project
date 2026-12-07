"""Bounded transaction snapshots used by the ROLLBACK command."""


class JournalLog:
    """A ring of before-state snapshots supporting multi-step replay."""

    MAX_SNAPSHOTS = 64

    def __init__(self):
        self.snapshots = []

    def record(self, snapshot):
        """Append a snapshot, dropping the oldest entry when capacity is full."""
        if len(self.snapshots) >= self.MAX_SNAPSHOTS:
            self.snapshots.pop(0)
        self.snapshots.append(snapshot)

    def rollback(self, count):
        """Return the target snapshot and remove the replayed mutations."""
        if count < 1 or count > len(self.snapshots):
            return None
        target_index = len(self.snapshots) - count
        target = self.snapshots[target_index]
        self.snapshots = self.snapshots[:target_index]
        return target

    def depth(self):
        """Expose the number of replayable mutations."""
        return len(self.snapshots)
