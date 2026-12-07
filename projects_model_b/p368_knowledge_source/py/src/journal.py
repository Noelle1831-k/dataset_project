"""Transaction journal holding bounded, replayable state snapshots."""


class JournalLog:
    """A stack of snapshots taken immediately before each mutation."""

    def __init__(self):
        self.snapshots = []

    def record(self, snapshot):
        self.snapshots.append(snapshot)

    def depth(self):
        return len(self.snapshots)

    def can_restore(self, steps):
        return 1 <= steps <= len(self.snapshots)

    def latest_version(self):
        if not self.snapshots:
            return None
        return self.snapshots[-1]["version"]

    def restore(self, steps):
        """Pop `steps` snapshots and return the state to replay, or None."""
        if not self.can_restore(steps):
            return None
        target = self.snapshots[-steps]
        del self.snapshots[-steps:]
        return target

    def clear(self):
        self.snapshots = []
