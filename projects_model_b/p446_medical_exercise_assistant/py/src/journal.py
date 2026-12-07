"""Mutation journal: snapshot recording and ordered rollback replay."""

class JournalLog:
    """A bounded-in-practice stack of pre-mutation registry frames."""

    def __init__(self):
        self.frames = []
        self.transactions = 0

    def record(self, registry):
        """Capture state before a successful mutation."""
        self.frames.append(registry.snapshot())
        self.transactions += 1

    def depth(self):
        return len(self.frames)

    def rollback(self, registry, steps):
        """Restore the frames immediately preceding the last mutations."""
        if steps < 1 or steps > 50:
            return "ERR RANGE"
        if not self.frames:
            return "ERR EMPTY"
        if steps > len(self.frames):
            return "ERR EMPTY"
        for _ in range(steps):
            registry.restore(self.frames.pop())
        return "OK ROLLBACK steps=" + str(steps)
