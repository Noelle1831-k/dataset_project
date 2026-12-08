"""Snapshot journal and rollback replay."""


class JournalLog:
    """A bounded stack of pre-mutation registry snapshots."""

    def __init__(self, capacity=2500):
        self._stack = []
        self._capacity = capacity

    def record(self, registry):
        """Store a snapshot before a successful mutation."""
        self._stack.append(registry.snapshot())
        if len(self._stack) > self._capacity:
            del self._stack[0]

    def depth(self):
        """Number of replayable mutations."""
        return len(self._stack)

    def rollback(self, registry, steps):
        """Restore up to `steps` snapshots and return the applied count."""
        if not self._stack:
            return -1
        applied = 0
        while applied < steps and self._stack:
            snap = self._stack.pop()
            registry.restore(snap)
            applied += 1
        return applied
