"""Snapshot journal backing the ROLLBACK command."""
from collections import deque


class JournalLog:
    """Keeps one pre-mutation snapshot per accepted change."""

    def __init__(self, capacity=2048):
        self.snapshots = deque()
        self.capacity = capacity

    def capture(self, state):
        """Record the state that existed before a mutation."""
        self.snapshots.append(state)
        while len(self.snapshots) > self.capacity:
            self.snapshots.popleft()

    def depth(self):
        """Number of replayable mutations."""
        return len(self.snapshots)

    def target(self, steps):
        """Return the snapshot to restore for a rollback of `steps`."""
        return self.snapshots[-steps]

    def rewind(self, steps):
        """Discard the newest `steps` snapshots after a successful restore."""
        for _ in range(steps):
            self.snapshots.pop()
        return self.depth()

    def reset(self):
        """Clear history, used by tests and hard recovery paths."""
        self.snapshots.clear()
        return self.depth()
