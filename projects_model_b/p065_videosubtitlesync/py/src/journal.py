"""Transactional snapshot journal with bounded rollback replay."""


class JournalLog:
    """A stack of full snapshots captured immediately before mutations."""
    def __init__(self):
        self._snapshots = []

    def depth(self):
        """Return the number of restorable transactions."""
        return len(self._snapshots)

    def record(self, registry):
        """Journal the registry state before a successful mutation."""
        self._snapshots.append(registry.snapshot())

    def can_rollback(self, steps):
        """Check requested depth against available snapshots."""
        return steps >= 1 and steps <= self.depth()

    def rollback(self, registry, steps):
        """Replay the newest snapshots and consume them."""
        if steps < 1 or steps > self.depth():
            return None
        for _ in range(steps):
            snapshot = self._snapshots.pop()
            registry.restore(snapshot)
        return registry.count()
