"""Transaction journal holding full-state snapshots for deterministic undo."""
from lexer import RuleError


class JournalLog:
    """A bounded stack of repository snapshots captured after mutations."""

    def __init__(self, limit=512):
        self.snapshots = []
        self.limit = limit

    def record(self, registry):
        """Record the post-mutation state, evicting the oldest if saturated."""
        self.snapshots.append(registry.snapshot())
        if len(self.snapshots) > self.limit:
            self.snapshots.pop(0)

    def depth(self):
        """Return the number of undoable mutation snapshots."""
        return len(self.snapshots)

    def rollback(self, registry, count):
        """Restore the state preceding the last count mutations."""
        if count < 1 or count > len(self.snapshots):
            raise RuleError("HISTORY")
        for _ in range(count):
            snapshot = self.snapshots.pop()
            registry.restore(snapshot)
        return self.depth()
