"""Bounded transaction journal holding detached pre-mutation snapshots."""


class Journal:
    """Append-only history with destructive multi-step rollback replay."""

    def __init__(self, limit=64):
        self.frames = []
        self.sequence = 0
        self.limit = limit

    def record(self, snapshot):
        """Append a sequence-tagged frame and evict the oldest if over limit."""
        self.sequence += 1
        self.frames.append((self.sequence, snapshot))
        if len(self.frames) > self.limit:
            self.frames.pop(0)

    def available(self):
        """Expose the number of snapshots currently eligible for replay."""
        return len(self.frames)

    def rollback(self, steps, restore):
        """Restore the oldest selected frame and discard that replay window."""
        if not self.frames:
            return {"ok": False, "code": "EMPTY"}
        if steps > len(self.frames):
            return {"ok": False, "code": "RANGE"}
        start = len(self.frames) - steps
        target = self.frames[start][1]
        del self.frames[start:]
        restore(target)
        return {"ok": True, "steps": steps, "history": len(self.frames)}
