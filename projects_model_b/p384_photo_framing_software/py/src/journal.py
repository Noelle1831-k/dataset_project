"""Mutation journal with snapshot recording and bounded replay."""


class Journal:
    """Maintains pre-mutation snapshots and a monotonic state revision."""

    def __init__(self):
        self._snapshots = []
        self._revision = 0
        self.replayed = 0

    def depth(self):
        """Number of undo points currently available."""
        return len(self._snapshots)

    def revision(self):
        """Current global mutation revision."""
        return self._revision

    def bump(self):
        """Advance the revision after a successful state transition."""
        self._revision += 1
        return self._revision

    def record(self, snapshot):
        """Store the state before a pending mutation."""
        self._snapshots.append(dict(snapshot))

    def rewind(self, steps):
        """Pop the requested history entries and return the oldest target."""
        target = None
        for _ in range(steps):
            target = self._snapshots.pop()
        self.replayed += steps
        return target

    def history_rows(self):
        """Describe remaining history depth for diagnostics."""
        return ["history depth=%d revision=%d replayed=%d" %
                (self.depth(), self.revision(), self.replayed)]
