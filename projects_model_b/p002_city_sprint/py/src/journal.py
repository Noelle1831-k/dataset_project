"""Transactional snapshots and LIFO rollback replay."""


class JournalLog:
    """Stores one pre-mutation registry image per successful write."""

    def __init__(self):
        self._snapshots = []

    def record(self, repository):
        """Capture the registry before a state-changing command."""
        self._snapshots.append(repository.snapshot())

    def depth(self):
        """Return the number of undoable transactions."""
        return len(self._snapshots)

    def undo(self, repository):
        """Restore the newest snapshot and return its identifier."""
        if not self._snapshots:
            return None
        snapshot = self._snapshots.pop()
        repository.restore(snapshot)
        return "snapshot"

    def clear(self):
        """Discard history when a session is explicitly reset."""
        self._snapshots = []
