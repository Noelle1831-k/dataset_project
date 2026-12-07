"""Bounded snapshot journal enabling deterministic multi-step rollback."""

from lexer import LineError

MAX_HISTORY = 600


class Journal:
    """A stack of complete registry snapshots taken before mutations."""

    def __init__(self):
        self.snapshots = []

    def capture(self, registry):
        """Record the pre-mutation state, refusing unbounded growth."""
        if len(self.snapshots) >= MAX_HISTORY:
            raise LineError("CAPACITY")
        self.snapshots.append(registry.snapshot())

    def rollback(self, registry, steps):
        """Restore at most `steps` snapshots and report how many were used."""
        restored = 0
        while restored < steps and self.snapshots:
            registry.restore(self.snapshots.pop())
            restored += 1
        return restored

    def depth(self):
        """Expose the number of undoable mutations for diagnostics."""
        return len(self.snapshots)
