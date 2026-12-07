"""Snapshot journal supporting deterministic multi-step rollback."""


class Journal:
    """A stack of complete pre-mutation registry snapshots."""

    def __init__(self):
        self.history = []

    def capture(self, registry):
        """Record state immediately before a successful mutation."""
        self.history.append(registry.snapshot())

    def size(self):
        """Return the number of undoable mutations."""
        return len(self.history)

    def rollback(self, registry, count):
        """Restore the state preceding the newest count mutations."""
        if count < 0 or count > len(self.history):
            return False
        target = len(self.history) - count
        if count > 0:
            registry.restore(self.history[target])
            del self.history[target:]
        return True
