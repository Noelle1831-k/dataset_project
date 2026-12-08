"""Transaction log and snapshot-based rollback replay."""
MAX_SNAPSHOTS = 1600


class JournalLog:
    """Ordered immutable arena snapshots; revision equals the last index."""

    def __init__(self):
        self._snapshots = []

    def reset(self, snapshot):
        """Start a fresh history rooted at revision zero."""
        self._snapshots = [snapshot]
        return 0

    def commit(self, snapshot):
        """Append a post-operation snapshot and return its revision."""
        if len(self._snapshots) >= MAX_SNAPSHOTS:
            self._snapshots.pop(1)
        self._snapshots.append(snapshot)
        return len(self._snapshots) - 1

    def undo(self, steps):
        """Restore N commits back, truncating the abandoned future."""
        target = len(self._snapshots) - 1 - steps
        if target < 0:
            return None
        snapshot = self._snapshots[target]
        self._snapshots = self._snapshots[:target + 1]
        return snapshot

    @property
    def revision(self):
        return len(self._snapshots) - 1

    def count(self):
        return len(self._snapshots)
