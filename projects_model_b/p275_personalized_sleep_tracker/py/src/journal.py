"""Snapshot journal and replayable rollback support."""
class JournalLog:
    """Stores one complete state image per successful version."""
    def __init__(self):
        self.snapshots = []

    def capture(self, repo):
        """Record the repository's current version."""
        self.snapshots.append(repo.snapshot())

    def rollback(self, repo, steps):
        """Restore a prior version and discard newer snapshots."""
        target = repo.version - steps
        if target < 0 or target >= len(self.snapshots):
            raise ValueError("ERR ROLLBACK")
        repo.restore(self.snapshots[target])
        del self.snapshots[target + 1:]
        return target

    def depth(self):
        """Return the number of retained state images."""
        return len(self.snapshots)

    def current(self):
        """Return the latest committed image, if any."""
        return self.snapshots[-1] if self.snapshots else None
