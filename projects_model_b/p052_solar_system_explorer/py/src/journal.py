"""Mutation journal and exact snapshot rollback."""


class Journal:
    """LIFO stack of repository states captured before mutations."""

    def __init__(self):
        self._history = []

    def record(self, snapshot):
        """Capture a state immediately before a successful mutation."""
        self._history.append(snapshot)

    def depth(self):
        """Number of undoable mutations."""
        return len(self._history)

    def can_rollback(self, steps):
        """Check whether the requested undo depth is available."""
        return steps <= len(self._history)

    def rollback(self, registry, steps):
        """Undo exactly steps mutations, restoring the oldest popped state."""
        if not self.can_rollback(steps):
            return False
        for _ in range(steps):
            snapshot = self._history.pop()
            registry.restore(snapshot)
        return True
