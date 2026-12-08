"""Transaction journal: snapshot recording and rollback replay."""

from registry import Repository

MAX_ENTRIES = 32


class JournalLog:
    """Bounded stack of full-state snapshots taken before mutations."""

    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def trim(self):
        """Evict the oldest snapshots beyond the retention window."""
        while len(self.entries) > MAX_ENTRIES:
            self.entries.pop(0)
        return len(self.entries)

    def record(self, repo):
        """Push a snapshot, then enforce the retention window."""
        self.entries.append(repo.snapshot())
        return self.trim() >= 0

    def rollback(self, repo, steps):
        """Replay up to `steps` snapshots backwards; return applied count."""
        applied = 0
        while applied < steps and self.entries:
            snap = self.entries.pop()
            repo.restore(snap)
            applied += 1
        return applied
