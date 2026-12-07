"""Bounded transaction journal holding pre-mutation repository snapshots."""

JOURNAL_LIMIT = 64


class JournalLog:
    """Ring-like log: oldest snapshot is discarded once the limit is reached."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self.limit = limit
        self.snapshots = []
        self.tags = []
        self.recorded = 0
        self.reverted = 0

    def record(self, registry, tag="OP"):
        """Capture the repository state just before a mutation is applied."""
        if len(self.snapshots) >= self.limit:
            self.snapshots.pop(0)
            self.tags.pop(0)
        self.snapshots.append(registry.snapshot())
        self.tags.append(tag)
        self.recorded += 1

    def depth(self):
        return len(self.snapshots)

    def last_tag(self):
        return self.tags[-1] if self.tags else "-"

    def rollback(self, steps):
        """Pop `steps` snapshots and return the state to restore, or None."""
        if steps <= 0 or steps > len(self.snapshots):
            return None
        state = None
        for _ in range(steps):
            state = self.snapshots.pop()
            self.tags.pop()
        self.reverted += 1
        return state
