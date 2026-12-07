"""Snapshot history and rollback support."""

import store as S


class History:
    def __init__(self):
        self.states = []
        self.limit = S.MAX_HISTORY

    def record(self, current):
        self.states.append(current.clone())
        if len(self.states) > self.limit:
            self.states.pop(0)

    def undo(self, current):
        if not self.states:
            return False
        saved = self.states.pop()
        current.restore(saved)
        return True

    def depth(self):
        return len(self.states)

    def clear(self):
        self.states = []
