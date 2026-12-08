"""Undo journal storing labeled pre-operation snapshots."""

from domain import state_snapshot, restore_snapshot


class JournalLog:
    """A bounded stack of transaction snapshots."""

    def __init__(self, capacity=64):
        self.capacity = capacity
        self.entries = []

    def reset(self):
        """Start a new run with an empty history."""
        self.entries = []

    def record(self, label, state):
        """Push the state as it existed immediately before an operation."""
        self.entries.append((label, state_snapshot(state)))
        if len(self.entries) > self.capacity:
            del self.entries[0]

    def size(self):
        """Return the number of replayable transactions."""
        return len(self.entries)

    def undo(self, state, requested):
        """Restore the newest snapshots and report how many were consumed."""
        actual = min(requested, len(self.entries))
        target = None
        labels = []
        for _ in range(actual):
            label, target = self.entries.pop()
            labels.append(label)
        if target is not None:
            restore_snapshot(state, target)
        return actual, labels

    def last_label(self):
        """Inspect the top transaction label without consuming it."""
        return self.entries[-1][0] if self.entries else None
