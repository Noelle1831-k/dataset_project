"""Pre-mutation snapshot journal and rollback cursor."""


class JournalLog:
    """Append-only stack of detached engine snapshots."""

    def __init__(self):
        self._snapshots = []

    def record(self, snapshot):
        """Record the state immediately before a successful mutation."""
        self._snapshots.append(snapshot)
        return len(self._snapshots)

    def depth(self):
        """Number of currently available rollback states."""
        return len(self._snapshots)

    def restore(self, steps):
        """Pop up to steps snapshots and return (snapshot, restored_count)."""
        take = min(int(steps), len(self._snapshots))
        if take <= 0:
            return None, 0
        snapshot = self._snapshots[-take]
        del self._snapshots[-take:]
        return snapshot, take

    def clear(self):
        """Discard all history."""
        self._snapshots = []


def create_journal():
    """Create an empty rollback journal."""
    return JournalLog()
