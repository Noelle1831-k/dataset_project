"""Undo journal holding full-state snapshots."""
class JournalLog:
    """Records one snapshot before every successful mutation."""
    def __init__(self):
        self.frames = []
    def record(self, registry):
        """Capture pre-mutation state."""
        self.frames.append(registry.snapshot())
    def depth(self):
        """Number of currently replayable mutations."""
        return len(self.frames)
    def empty(self):
        """True when no rollback frame remains."""
        return len(self.frames) == 0
    def rollback(self, registry, steps):
        """Replay backward and discard consumed snapshots."""
        actual = min(steps, len(self.frames))
        if actual:
            registry.restore(self.frames[-actual])
            del self.frames[-actual:]
        return actual
    def clear(self):
        """Drop all replay history."""
        self.frames = []
