"""Mutation journal: snapshot recording and rollback replay."""

MAX_DEPTH = 50


class JournalLog:
    """Keeps the pre-state of the last N mutating operations."""

    def __init__(self, registry):
        self.registry = registry
        self.history = []

    def depth(self):
        return len(self.history)

    def record(self):
        """Called right before a mutation; drops the oldest entry at cap."""
        self.history.append(self.registry.snapshot())
        if len(self.history) > MAX_DEPTH:
            del self.history[0]

    def can_undo(self, steps):
        return 1 <= steps <= len(self.history)

    def undo(self, steps):
        """Restore the snapshot taken before the oldest of `steps` mutations."""
        target = self.history[-steps]
        del self.history[-steps:]
        self.registry.restore(target)
        return self.depth()

    def describe(self):
        return "depth=%d cap=%d" % (self.depth(), MAX_DEPTH)
