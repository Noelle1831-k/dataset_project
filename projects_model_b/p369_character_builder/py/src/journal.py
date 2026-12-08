"""Bounded transaction snapshots and rollback replay."""

MAX_FRAMES = 256


class JournalLog:
    """Stores post-mutation registry frames and replays older states."""

    def __init__(self, registry, limit=MAX_FRAMES):
        self.registry = registry
        self.limit = limit
        self.frames = []
        self.applied_total = 0

    def record(self, label):
        """Record the current state after a successful mutation."""
        self.frames.append(self.registry.snapshot())
        self.applied_total += 1
        if len(self.frames) > self.limit:
            self.frames.pop(0)
        return len(self.frames)

    def available(self):
        """Return how many successful mutation frames can still be undone."""
        return len(self.frames)

    def rollback(self, steps):
        """Restore the state preceding the last `steps` mutations."""
        if steps < 1:
            return None
        if not self.frames:
            return None
        if steps > len(self.frames):
            return None
        target = len(self.frames) - steps - 1
        snapshot = self.frames[target] if target >= 0 else {}
        self.frames = self.frames[:target + 1]
        self.registry.restore(snapshot)
        return len(self.frames)

    def reset(self):
        """Discard all retained history while preserving aggregate counters."""
        self.frames = []

    def depth(self):
        """Expose frame depth for diagnostic summaries."""
        return len(self.frames)
