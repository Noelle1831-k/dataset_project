"""Snapshot journal with deterministic multi-step rollback."""


class Journal:
    """A stack of complete pre-mutation registry snapshots."""

    def __init__(self):
        self.snapshots = []

    def record(self, reg):
        """Record the state immediately before a mutation."""
        self.snapshots.append(reg.snapshot())

    def rollback(self, reg, count):
        """Restore the state that preceded the last `count` mutations."""
        if not self.snapshots:
            return "ERR EMPTY"
        if count < 1 or count > len(self.snapshots):
            return "ERR RANGE n=%d" % count
        chosen = None
        for _ in range(count):
            chosen = self.snapshots.pop()
        reg.restore(chosen)
        return "OK ROLLBACK restored=%d total=%d" % (count, len(reg.monsters))

    def depth(self):
        """Expose the number of retained undo points."""
        return len(self.snapshots)
