"""Transaction snapshot history and rollback replay."""


class JournalLog:
    """A stack of complete registry snapshots taken before mutations."""

    def __init__(self, initial_snapshot):
        self._snapshots = [("INIT", initial_snapshot)]

    def history(self):
        """Return the number of currently undoable mutations."""
        return len(self._snapshots) - 1

    def record(self, label, snapshot):
        """Record the pre-mutation state of a successful operation."""
        self._snapshots.append((label, snapshot))

    def rollback(self, registry, steps):
        """Restore the state preceding the requested number of mutations."""
        available = self.history()
        if available <= 0:
            return False, "EMPTY", 0
        if steps < 1 or steps > available:
            return False, "ARG", 0
        for _ in range(steps):
            self._snapshots.pop()
        label, snapshot = self._snapshots[-1]
        registry.restore(snapshot)
        return True, "", self.history()

    def last_label(self):
        """Expose the latest transaction label for future auditing."""
        return self._snapshots[-1][0]
