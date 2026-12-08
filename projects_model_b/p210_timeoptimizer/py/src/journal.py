"""Append-only snapshot log with validated historical replay."""

from domain import DomainError, ERR_ARG, ERR_LIMIT

MAX_VERSIONS = 768


class JournalLog:
    """Stores one cloned registry snapshot per committed version."""

    def __init__(self):
        self.snapshots = [[]]

    def version(self):
        """Return the newest committed revision number."""
        return len(self.snapshots) - 1

    def can_record(self):
        """Reserve capacity before mutating live state."""
        return len(self.snapshots) < MAX_VERSIONS

    def record(self, tasks):
        """Append a deep copy and return its revision number."""
        if not self.can_record():
            raise DomainError(ERR_LIMIT)
        snap = [task.clone() for task in tasks]
        self.snapshots.append(snap)
        return len(self.snapshots) - 1

    def restore(self, version):
        """Return a defensive copy of a historical snapshot."""
        if version < 0 or version >= len(self.snapshots):
            raise DomainError(ERR_ARG)
        return [task.clone() for task in self.snapshots[version]]
