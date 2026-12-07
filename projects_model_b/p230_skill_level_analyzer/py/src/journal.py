"""Transactional snapshot history and deterministic rollback replay."""


class JournalLog:
    """A bounded ordered list of pre-mutation registry snapshots."""

    def __init__(self, limit=100):
        self._limit = limit
        self._entries = []

    def record(self, registry, label):
        """Store the state before a successful mutation."""
        self._entries.append((label, registry.snapshot()))
        if len(self._entries) > self._limit:
            self._entries.pop(0)

    def depth(self):
        """Number of currently replayable transactions."""
        return len(self._entries)

    def labels(self):
        """Readable transaction labels, oldest first."""
        return [label for label, _state in self._entries]

    def rollback(self, registry, steps):
        """Restore the state before the last `steps` transactions."""
        if steps < 1 or steps > len(self._entries):
            return False
        pivot = len(self._entries) - steps
        target = self._entries[pivot][1]
        registry.restore(target)
        del self._entries[pivot:]
        return True

    def clear(self):
        """Forget history, mainly useful for explicit test setup."""
        self._entries = []
