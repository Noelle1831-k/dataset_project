"""Revision history, immutable snapshots, and rollback replay."""


class JournalLog:
    """Append-only revision timeline until an explicit rollback."""

    def __init__(self):
        self._snapshots = [{}]

    @property
    def revision(self):
        return len(self._snapshots) - 1

    def commit(self, snapshot):
        self._snapshots.append(snapshot)
        return self.revision

    def can_restore(self, revision):
        return 0 <= revision <= self.revision

    def snapshot_at(self, revision):
        if not self.can_restore(revision):
            return None
        return self._snapshots[revision]

    def rollback(self, revision):
        """Restore a revision and permanently discard newer snapshots."""
        if not self.can_restore(revision):
            return None
        selected = self._snapshots[revision]
        self._snapshots = self._snapshots[: revision + 1]
        return selected

    def depth(self):
        return len(self._snapshots)
