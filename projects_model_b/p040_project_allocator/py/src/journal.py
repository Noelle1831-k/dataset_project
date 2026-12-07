"""Snapshot history and deterministic rollback replay."""
import copy


class JournalLog:
    """A bounded stack of complete state snapshots."""

    def __init__(self, limit=1000):
        self.snapshots = []
        self.limit = limit

    def depth(self):
        return len(self.snapshots)

    def capture(self, state):
        """Record the pre-mutation state; oldest entries age out at the limit."""
        self.snapshots.append(copy.deepcopy(state))
        if len(self.snapshots) > self.limit:
            self.snapshots.pop(0)

    def can_restore(self, steps):
        return steps > 0 and steps <= len(self.snapshots)

    def restore(self, steps):
        """Pop the requested snapshots and return the last restored state."""
        restored = None
        for _ in range(steps):
            restored = self.snapshots.pop()
        return restored

    def clear(self):
        self.snapshots = []
