"""Transaction history log with snapshot recording and rollback replay."""


class Journal:
    """A stack of garage snapshots, one after each successful mutation."""

    def __init__(self):
        self._entries = []

    def clear(self):
        self._entries = []

    def record(self, registry):
        """Store the post-mutation state of the registry."""
        self._entries.append(registry.snapshot())

    def depth(self):
        return len(self._entries)

    def rollback(self, registry, steps):
        """Restore the state `steps` mutations back; False if too shallow."""
        if steps <= 0 or steps >= len(self._entries):
            return False
        target = self._entries[len(self._entries) - 1 - steps]
        registry.restore(target)
        del self._entries[len(self._entries) - steps:]
        return True
