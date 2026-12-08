"""Snapshot journal for deterministic rollback replay."""
import copy


class JournalLog:
    """Stores complete pre-operation snapshots in LIFO order."""

    def __init__(self):
        self.snapshots = []
        self.rollbacks = 0

    def clear(self):
        """Discard all history for a fresh run."""
        self.snapshots = []
        self.rollbacks = 0

    def record(self, state, enemies):
        """Capture a deep copy before a state-changing operation."""
        self.snapshots.append((copy.deepcopy(state), copy.deepcopy(enemies)))

    def undo(self):
        """Pop and return the newest snapshot, or None when history is empty."""
        if not self.snapshots:
            return None
        self.rollbacks += 1
        return self.snapshots.pop()

    def depth(self):
        """Number of available rollback points."""
        return len(self.snapshots)
