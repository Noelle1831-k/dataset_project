"""Transaction journal capturing registry state before each mutation."""


class JournalLog:
    """Bounded-by-use stack of full-state snapshots for rollback."""

    def __init__(self):
        self.entries = []

    def record(self, registry):
        """Capture state before the caller performs one successful mutation."""
        self.entries.append(registry.snapshot())

    def __len__(self):
        return len(self.entries)

    def rollback(self, registry, steps):
        """Restore the snapshot N mutations back and discard newer entries."""
        if steps < 0 or steps > len(self.entries):
            return False
        if steps > 0:
            target = self.entries[-steps]
            registry.restore(target)
            del self.entries[-steps:]
        return True

    def clear(self):
        self.entries = []
