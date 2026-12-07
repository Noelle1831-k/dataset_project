"""Snapshot history and deterministic rollback for registry mutations."""
from lexer import LexError


class JournalLog:
    """A stack of pre-mutation registry snapshots."""

    def __init__(self):
        self.snapshots = []

    def record(self, registry):
        """Capture state immediately before a successful mutation."""
        self.snapshots.append(registry.clone())

    def depth(self):
        """Expose the number of undo points for diagnostics."""
        return len(self.snapshots)

    def rollback(self, registry, steps):
        """Restore the state before the last N mutations."""
        if steps > len(self.snapshots):
            raise LexError("ROLLBACK_RANGE")
        if steps == 0:
            return 0
        index = len(self.snapshots) - steps
        snapshot = self.snapshots[index]
        registry.restore(snapshot)
        self.snapshots = self.snapshots[:index]
        return steps
