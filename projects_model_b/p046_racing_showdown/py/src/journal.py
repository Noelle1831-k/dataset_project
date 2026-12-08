"""Full-state transaction journal and exact rollback replay."""
import copy


class Journal:
    """Bounded LIFO snapshot log with deterministic multi-step undo."""

    def __init__(self, limit=50):
        self.limit = limit
        self.snapshots = []

    def push(self, state):
        """Record a deep snapshot before a successful mutation."""
        if len(self.snapshots) >= self.limit:
            self.snapshots.pop(0)
        self.snapshots.append(copy.deepcopy(state))

    def undo(self, state, steps):
        """Restore ``steps`` snapshots; require all of them to exist."""
        if steps < 1 or steps > self.limit or len(self.snapshots) < steps:
            return None, "NO_HISTORY"
        for _ in range(steps):
            state = self.snapshots.pop()
        return state, None

    def depth(self):
        """Return the number of currently available rollback points."""
        return len(self.snapshots)

    def clear(self):
        """Discard all snapshots, used by a fresh INIT."""
        self.snapshots = []
