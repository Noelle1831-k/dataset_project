"""Bounded transaction history used for deterministic campaign rollback."""
MAX_FRAMES = 128


class JournalLog:
    """A stack of copied world/empire frames, newest last."""

    def __init__(self, limit=MAX_FRAMES):
        self.frames = []
        self.limit = limit

    def clear(self):
        """Discard history after a fresh INIT."""
        self.frames = []

    def size(self):
        """Current number of restorable snapshots."""
        return len(self.frames)

    def record(self, frame):
        """Push a frame, evicting the oldest history when full."""
        if len(self.frames) >= self.limit:
            self.frames.pop(0)
        self.frames.append(frame)

    def rewind(self, steps):
        """Pop exactly `steps` frames and return the most recent one."""
        if steps <= 0 or steps > len(self.frames):
            return None
        target = self.frames[-steps]
        del self.frames[-steps:]
        return target
