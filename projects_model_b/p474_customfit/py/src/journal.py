"""Transaction journal holding pre-mutation registry snapshots."""

CAPACITY = 64


class JournalLog:
    """Bounded LIFO history used by the ROLLBACK command."""

    def __init__(self):
        self.entries = []

    def record(self, repo, label):
        self.entries.append((label, repo.snapshot()))
        if len(self.entries) > CAPACITY:
            del self.entries[0]

    def depth(self):
        return len(self.entries)

    def rollback(self, repo, steps):
        if steps < 1 or steps > len(self.entries):
            return None
        target = len(self.entries) - steps
        snapshot = self.entries[target][1]
        repo.restore(snapshot)
        del self.entries[target:]
        return steps
