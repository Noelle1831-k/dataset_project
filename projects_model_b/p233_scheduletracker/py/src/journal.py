"""Transactional history snapshots and rollback replay."""


class JournalLog:
    """Bounded-by-use stack of complete pre-mutation registry snapshots."""

    def __init__(self):
        self._snapshots = []

    def depth(self):
        """Return the number of replayable checkpoints."""
        return len(self._snapshots)

    def record(self, registry):
        """Store an independent clone before a successful mutation."""
        self._snapshots.append(registry.snapshot())

    def rollback(self, registry, steps):
        """Restore states in reverse mutation order and return applied count."""
        applied = 0
        remaining = steps
        while remaining > 0 and self._snapshots:
            state = self._snapshots.pop()
            registry.restore(state)
            applied += 1
            remaining -= 1
        return applied

    def clear(self):
        """Discard all checkpoints, used when a fresh engine starts."""
        self._snapshots = []

    def latest_count(self):
        """Inspect the task count of the newest checkpoint, if any."""
        if not self._snapshots:
            return -1
        return len(self._snapshots[-1])
