"""Snapshot history and rollback replay for catalog mutations."""

from registry import Repository


class JournalLog:
    """Stores post-mutation snapshots for exact state restoration."""

    def __init__(self):
        self._snapshots = []

    def record(self, repository):
        """Append the repository state produced by one mutation."""
        self._snapshots.append(repository.snapshot())

    def rollback(self, count):
        """Restore the state before the last `count` mutations."""
        size = len(self._snapshots)
        if count < 1 or count > size:
            return None, "ERR HISTORY"
        keep = size - count
        if keep == 0:
            state = {}
        else:
            state = self._snapshots[keep - 1]
        self._snapshots = self._snapshots[:keep]
        return state, None

    def depth(self):
        """Number of replayable mutations."""
        return len(self._snapshots)

    def latest(self):
        """Most recent snapshot, or an empty state."""
        if not self._snapshots:
            return {}
        return self._snapshots[-1]


def restore_into(repository, snapshot):
    """Apply a journal snapshot to a repository."""
    if snapshot is None:
        repository.restore({})
        return False
    repository.restore(snapshot)
    return True
