"""Snapshot transaction log supporting deterministic rollback replay."""


class JournalLog:
    """Append-only stack of detached network snapshots."""

    def __init__(self):
        self.snaps = [(0, [])]

    def record(self, snap):
        self.snaps.append(snap)
        return len(self.snaps) - 1

    def depth(self):
        return len(self.snaps) - 1

    def can_rewind(self, steps):
        """True when at least `steps` committed snapshots are available."""
        if steps < 1:
            return False
        return steps <= self.depth()

    def rewind(self, steps):
        """Drop the newest `steps` snapshots and return the restored one."""
        keep = len(self.snaps) - steps
        del self.snaps[keep:]
        return self.snaps[-1]

    def current(self):
        return self.snaps[-1]

    def entries(self):
        return len(self.snaps)
