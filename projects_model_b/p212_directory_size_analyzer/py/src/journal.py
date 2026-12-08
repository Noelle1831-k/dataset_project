"""Transaction journal with snapshot frames and replay-style rollback."""

from lexer import ParseError

JOURNAL_STEPS_MAX = 32
JOURNAL_DEPTH_MAX = 2048


class JournalLog:
    """Stack of pre-mutation snapshots; each frame also stores its label."""

    def __init__(self):
        self.frames = []

    def depth(self):
        return len(self.frames)

    def push(self, label, snapshot):
        """Record a snapshot taken immediately before a mutation."""
        if len(self.frames) >= JOURNAL_DEPTH_MAX:
            raise ParseError("LIMIT", "journal is full")
        self.frames.append((label, snapshot))

    def peek(self):
        if not self.frames:
            return None
        return self.frames[-1]

    def rollback(self, registry, steps):
        """Restore the snapshot from `steps` mutations ago."""
        if not self.frames:
            raise ParseError("EMPTY", "no journal history")
        if steps < 1 or steps > len(self.frames):
            raise ParseError("RANGE", "rollback depth")
        index = len(self.frames) - steps
        label, snapshot = self.frames[index]
        registry.restore(snapshot)
        del self.frames[index:]
        return label

    def labels(self):
        """Labels in chronological order, for auditing."""
        return [label for label, _ in self.frames]
