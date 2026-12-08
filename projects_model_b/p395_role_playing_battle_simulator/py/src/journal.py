"""Bounded undo journal storing complete pre-action snapshots."""


class JournalLog:
    """LIFO history with a deterministic capacity."""

    def __init__(self, capacity=64):
        self.capacity = capacity
        self._snapshots = []

    def clear(self):
        """Discard all history (used by INIT)."""
        self._snapshots.clear()

    def record(self, tick, units):
        """Record immutable state before an action."""
        if len(self._snapshots) >= self.capacity:
            self._snapshots.pop(0)
        self._snapshots.append((tick, {uid: unit.clone() for uid, unit in units.items()}))

    def undo(self):
        """Pop the newest complete snapshot."""
        if not self._snapshots:
            return None
        return self._snapshots.pop()

    def depth(self):
        """Expose the number of undo frames."""
        return len(self._snapshots)
