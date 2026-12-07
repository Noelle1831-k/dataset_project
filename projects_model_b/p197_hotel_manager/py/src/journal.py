"""Bounded snapshot journal and exact rollback replay."""

from domain import JOURNAL_LIMIT


class JournalLog:
    """A FIFO of deep-copied states taken before successful mutations."""

    def __init__(self):
        self.snapshots = []

    def clear(self):
        """Discard all timeline checkpoints."""
        self.snapshots.clear()

    def capture(self, state):
        """Store a deep copy and evict the oldest checkpoint at capacity."""
        self.snapshots.append(state.clone())
        if len(self.snapshots) > JOURNAL_LIMIT:
            self.snapshots.pop(0)

    def rollback(self, steps):
        """Pop `steps` checkpoints and return the oldest restored state copy."""
        if steps < 1 or steps > len(self.snapshots):
            return None
        index = len(self.snapshots) - steps
        restored = self.snapshots[index].clone()
        del self.snapshots[index:]
        return restored

    def size(self):
        """Number of currently available rollback checkpoints."""
        return len(self.snapshots)
