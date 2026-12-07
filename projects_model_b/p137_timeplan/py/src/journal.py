"""Bounded snapshot journal and deterministic rollback replay."""
CAPACITY = 256


class JournalLog:
    """Keeps pre-mutation snapshots; older entries are evicted past capacity."""

    def __init__(self):
        self.entries = []

    def capture(self, snapshot):
        """Record state prior to one successful mutation."""
        self.entries.append(snapshot)
        if len(self.entries) > CAPACITY:
            self.entries.pop(0)

    def depth(self):
        """Number of currently replayable mutations."""
        return len(self.entries)

    def rollback(self, steps, registry):
        """Restore a snapshot and discard newer history; None on bad range."""
        if steps < 1 or steps > len(self.entries):
            return None
        index = len(self.entries) - steps
        snapshot = self.entries[index]
        del self.entries[index:]
        registry.restore(snapshot)
        return len(snapshot)

    def reset(self):
        """Clear history after an explicit state replacement."""
        self.entries = []
