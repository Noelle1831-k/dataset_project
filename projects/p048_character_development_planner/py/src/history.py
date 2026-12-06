"""Bounded snapshot history and inverse state replay."""

MAX_HISTORY = 100


class History:
    """A stack of full pre-mutation snapshots with action labels."""

    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def can_undo(self):
        return len(self.entries) > 0

    def record(self, state, label):
        if label not in ("ADD", "PLAN"):
            label = "STATE"
        if len(self.entries) >= MAX_HISTORY:
            self.entries.pop(0)
        self.entries.append((label, state.clone()))

    def undo(self, state):
        if not self.can_undo():
            return None
        label, snapshot = self.entries.pop()
        state.restore(snapshot)
        return label

    def size(self):
        return len(self.entries)
