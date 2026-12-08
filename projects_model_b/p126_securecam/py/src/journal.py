"""Bounded transaction journal and snapshot replay."""

HISTORY_LIMIT = 200


class JournalLog:
    """FIFO-capped history of pre-mutation registry snapshots."""

    def __init__(self):
        self.entries = []

    def record(self, action, snapshot):
        """Record one successful mutation before applying it."""
        self.entries.append({"action": action, "state": snapshot})
        if len(self.entries) > HISTORY_LIMIT:
            self.entries.pop(0)

    def depth(self):
        """Return the number of replayable mutations."""
        return len(self.entries)

    def can_rollback(self, steps):
        """Check an already validated rollback request."""
        return 1 <= steps <= self.depth()

    def rollback(self, registry, steps):
        """Restore snapshots newest-first and return applied steps."""
        applied = 0
        while applied < steps and self.entries:
            entry = self.entries.pop()
            registry.restore(entry["state"])
            applied += 1
        return applied

    def last_action(self):
        """Expose the most recent action for diagnostics."""
        return self.entries[-1]["action"] if self.entries else None
