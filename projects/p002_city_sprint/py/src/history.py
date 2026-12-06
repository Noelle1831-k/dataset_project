from store import copy_state, restore_state


MAX_HISTORY = 32


class History:
    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def record(self, state, kind):
        if len(self.entries) >= MAX_HISTORY:
            del self.entries[0]
        self.entries.append((kind, copy_state(state)))

    def undo(self, state):
        if not self.entries:
            return None
        kind, snapshot = self.entries.pop()
        restore_state(state, snapshot)
        return kind

    def size(self):
        return len(self.entries)

    def is_empty(self):
        return len(self.entries) == 0
