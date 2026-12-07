"""Snapshot journal: records mutation states and replays them for ROLLBACK."""
from registry import Registry

MAX_SNAPSHOTS = 200


class Journal:
    """Baseline snapshot at index 0, one additional snapshot per mutation."""

    def __init__(self, registry):
        self.snapshots = [registry.snapshot()]

    def depth(self):
        """How many mutations can currently be undone."""
        return len(self.snapshots) - 1

    def record(self, registry):
        """Append the post-mutation state, dropping the oldest undo step if full."""
        self.snapshots.append(registry.snapshot())
        if len(self.snapshots) > MAX_SNAPSHOTS:
            del self.snapshots[1]

    def rollback(self, registry, steps):
        """Restore the state `steps` mutations ago; return the new match count or None."""
        if steps < 1 or steps > self.depth():
            return None
        target = len(self.snapshots) - 1 - steps
        restored = registry.restore(self.snapshots[target])
        self.snapshots = self.snapshots[:target + 1]
        return restored
