"""Snapshot history and transactional rollback support."""

MAX_HISTORY = 32


class JournalError(Exception):
    """A rollback request that cannot be satisfied."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class JournalLog:
    """A bounded stack of complete game snapshots."""

    def __init__(self, limit=MAX_HISTORY):
        self.limit = limit
        self.frames = []

    def reset(self):
        """Clear all rollback history."""
        self.frames = []

    def count(self):
        """Current number of stored frames."""
        return len(self.frames)

    def capture(self, snapshot):
        """Push a snapshot, dropping the oldest when full."""
        if len(self.frames) >= self.limit:
            self.frames.pop(0)
        self.frames.append(snapshot)

    def undo(self, steps):
        """Pop steps frames and return the restored snapshot."""
        if steps < 1 or steps > len(self.frames):
            raise JournalError("HISTORY")
        target = None
        for _ in range(steps):
            target = self.frames.pop()
        return target
