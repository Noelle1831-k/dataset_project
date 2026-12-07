"""Full-state snapshot journal used by deterministic rollback."""


class JournalLog:
    """A LIFO stack of pre-mutation registry and budget snapshots."""

    def __init__(self):
        self._snapshots = []

    def depth(self):
        return len(self._snapshots)

    def remember(self, entries, budget):
        self._snapshots.append((entries, int(budget)))

    def rollback(self, steps):
        if steps < 1 or steps > len(self._snapshots):
            return None
        index = len(self._snapshots) - steps
        saved = self._snapshots[index]
        del self._snapshots[index:]
        return saved

    def clear(self):
        self._snapshots = []

    def last_budget(self):
        if not self._snapshots:
            return None
        return self._snapshots[-1][1]
