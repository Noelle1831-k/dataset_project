"""Bounded transaction journal and rollback replay."""
class JournalLog:
    """LIFO snapshots taken immediately before successful mutations."""

    def __init__(self, limit=32):
        self.limit = limit
        self.snapshots = []
        self.history = []
        self.recorded = 0

    def record(self, repo, label):
        """Append a pre-operation snapshot and transaction label."""
        snapshot = repo.snapshot()
        snapshot["label"] = label
        self.snapshots.append(snapshot)
        self.history.append(label)
        self.recorded += 1
        while len(self.snapshots) > self.limit:
            self.snapshots.pop(0)
            self.history.pop(0)

    def rollback(self, repo, steps):
        """Replay n snapshots backwards; return the final restored state."""
        if steps < 1 or steps > len(self.snapshots):
            return None
        restored = None
        for _ in range(steps):
            restored = self.snapshots.pop()
            if self.history:
                self.history.pop()
            repo.restore(restored)
        repo.rollbacks += steps
        self.history.append(f"ROLLBACK:{steps}")
        return restored

    def depth(self):
        """Expose the number of currently available undo steps."""
        return len(self.snapshots)
