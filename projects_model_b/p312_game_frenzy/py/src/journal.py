"""Append-only snapshot journal and replay-based rollback support."""


class JournalLog:
    """Stores complete pre-mutation snapshots for deterministic rewinds."""

    def __init__(self):
        self.frames = []

    def clear(self):
        self.frames = []

    def depth(self):
        return len(self.frames)

    def push(self, snapshot):
        self.frames.append(snapshot)

    def undo(self, depth):
        """Pop exactly `depth` frames and return the oldest restored state."""
        if depth < 1:
            return None, "BAD_ARG"
        if not self.frames:
            return None, "NO_HISTORY"
        if depth > len(self.frames):
            return None, "ROLLBACK_RANGE"
        restored = None
        for _ in range(depth):
            restored = self.frames.pop()
        return restored, None
