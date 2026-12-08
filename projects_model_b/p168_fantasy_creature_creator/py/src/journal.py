"""Bounded undo journal holding registry snapshots taken before mutations."""

MAX_DEPTH = 64


class JournalLog:
    """FIFO-capped stack of pre-mutation snapshots; newest entry is last."""

    def __init__(self, max_depth=MAX_DEPTH):
        self.entries = []
        self.max_depth = max_depth

    def depth(self):
        """How many undo steps are currently replayable."""
        return len(self.entries)

    def record(self, snapshot):
        """Push the state observed immediately before a mutation."""
        self.entries.append(snapshot)
        if len(self.entries) > self.max_depth:
            del self.entries[0]

    def undo(self, steps):
        """Pop up to `steps` snapshots, newest first, reporting the real count."""
        taken = []
        while steps > 0 and self.entries:
            taken.append(self.entries.pop())
            steps -= 1
        return taken, len(taken)

    def clear(self):
        """Drop all replayable history (used by explicit reset paths)."""
        self.entries = []
