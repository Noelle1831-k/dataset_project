"""Bounded mutation history and snapshot replay."""

MAX_HISTORY = 1024


class JournalLog:
    """LIFO stack of complete pre-mutation registry snapshots."""

    def __init__(self, limit=MAX_HISTORY):
        self.entries = []
        self.limit = limit

    def record(self, state):
        """Append a snapshot, evicting the oldest when saturated."""
        if len(self.entries) >= self.limit:
            del self.entries[0]
        self.entries.append(state)

    def count(self):
        """Number of replayable mutations."""
        return len(self.entries)

    def can_rollback(self, steps):
        """Whether the requested replay depth exists."""
        return steps >= 1 and steps <= len(self.entries)

    def rollback(self, registry, steps):
        """Restore the state preceding the final `steps` mutations."""
        state = self.entries[-steps]
        del self.entries[-steps:]
        registry.restore(state)
        return state
