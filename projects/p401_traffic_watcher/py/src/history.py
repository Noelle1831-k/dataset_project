"""Bounded snapshot stack used by the UNDO command."""

MAX_HISTORY = 256


class History:
    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def is_empty(self):
        return len(self.entries) == 0

    def _trim(self):
        while len(self.entries) > MAX_HISTORY:
            self.entries.pop(0)

    def record(self, action, store):
        self.entries.append((action, store.snapshot()))
        self._trim()

    def undo(self, store):
        if not self.entries:
            return None
        action, snapshot = self.entries.pop()
        store.restore(snapshot)
        return action

    def clear(self):
        self.entries = []
