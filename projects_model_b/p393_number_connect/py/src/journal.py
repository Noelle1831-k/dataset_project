"""Transaction journal holding pre-mutation snapshots for undo replay."""

MAX_DEPTH = 512


class Journal:
    """Bounded stack of board snapshots."""

    def __init__(self):
        self.frames = []

    def clear(self):
        """Drop all recorded history."""
        self.frames = []

    def size(self):
        """Current number of replayable frames."""
        return len(self.frames)

    def record(self, snapshot):
        """Push a snapshot, trimming oldest frames past MAX_DEPTH."""
        self.frames.append(snapshot)
        if len(self.frames) > MAX_DEPTH:
            self.frames = self.frames[-MAX_DEPTH:]

    def replay(self, count):
        """Pop up to count frames and return the state to restore."""
        if not self.frames:
            return None
        take = count
        if take > len(self.frames):
            take = len(self.frames)
        target = self.frames[-take]
        self.frames = self.frames[:-take]
        return target

    def peek(self):
        """Most recent snapshot without mutating the stack."""
        if not self.frames:
            return None
        return self.frames[-1]
