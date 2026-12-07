"""Snapshot journal implementing deterministic multi-step rollback."""


class JournalLog:
    """A bounded-by-input history of pre-mutation repository snapshots."""

    def __init__(self):
        self._snapshots = []

    def capture(self, registry):
        """Record repository state immediately before a successful mutation."""
        self._snapshots.append(registry.snapshot())

    def depth(self):
        """Return the number of currently replayable mutations."""
        return len(self._snapshots)

    def rollback(self, registry, steps):
        """Replay snapshots backwards and return the number restored."""
        if steps < 1 or steps > len(self._snapshots):
            raise ValueError("RANGE")
        for _ in range(steps):
            registry.restore(self._snapshots.pop())
        return steps

    def clear(self):
        """Discard all snapshots, primarily for explicit lifecycle resets."""
        self._snapshots = []
