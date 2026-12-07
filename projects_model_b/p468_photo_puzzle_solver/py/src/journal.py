"""Undo journal storing complete pre-mutation snapshots."""


class Journal:
    """A bounded-by-caller stack of registry snapshots."""

    def __init__(self):
        self.snapshots = []

    def record(self, registry):
        """Capture state immediately before a successful mutation."""
        self.snapshots.append(registry.snapshot())

    def depth(self):
        """Return the number of undo steps available."""
        return len(self.snapshots)

    def can_rollback(self, count):
        """Check that a requested undo depth exists."""
        return 1 <= count <= len(self.snapshots)

    def rollback(self, registry, count):
        """Restore the state before the earliest of the last count mutations."""
        chosen = self.snapshots[-count:]
        del self.snapshots[-count:]
        registry.restore(chosen[0])
        return len(self.snapshots)
