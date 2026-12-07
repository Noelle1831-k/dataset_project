"""Snapshot journal enabling deterministic rollback of mutations."""


JOURNAL_LIMIT = 200


class JournalLog:
    """Bounded stack of registry snapshots recorded before each mutation."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self.limit = limit
        self.entries = []
        self.total_captures = 0

    def capture(self, registry):
        """Record the pre-mutation state, evicting the oldest entry."""
        self.entries.append(registry.snapshot())
        self.total_captures += 1
        while len(self.entries) > self.limit:
            self.entries.pop(0)

    def depth(self):
        """Number of undoable steps currently retained."""
        return len(self.entries)

    def rollback(self, steps, registry):
        """Replay up to `steps` snapshots; returns how many were undone."""
        undone = 0
        while undone < steps and len(self.entries) > 0:
            snapshot = self.entries.pop()
            registry.restore(snapshot)
            undone += 1
        return undone

    def clear(self):
        """Drop every retained snapshot without touching the registry."""
        self.entries = []

    def describe(self):
        """Compact status string used by INSPECT-style diagnostics."""
        return "depth=%d captures=%d" % (len(self.entries), self.total_captures)
