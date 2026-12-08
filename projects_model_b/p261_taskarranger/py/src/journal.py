"""Snapshot journal and deterministic rollback replay."""
from lexer import CliError


class Journal:
    """Stores pre-mutation repository snapshots in arrival order."""

    def __init__(self):
        self.snapshots = []

    def capture(self, repository):
        self.snapshots.append(repository.snapshot())

    def depth(self):
        return len(self.snapshots)

    def can_rollback(self, steps):
        """Report whether the requested number of snapshots is available."""
        return 1 <= steps <= 64 and steps <= len(self.snapshots)

    def _select_target(self, steps):
        if not self.can_rollback(steps):
            raise CliError("NO_HISTORY")
        return self.snapshots[-steps]

    def rollback(self, repository, steps):
        """Restore the snapshot immediately before the selected transaction."""
        target = self._select_target(steps)
        del self.snapshots[-steps:]
        repository.restore(target)
        return len(target)
