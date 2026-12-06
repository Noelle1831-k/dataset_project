"""Bounded undo stack storing full pre-mutation snapshots."""

import store as store_mod

MAX_HISTORY = 128


class History:
    def __init__(self, limit=MAX_HISTORY):
        self.stack = []
        self.limit = limit

    def push(self, store):
        if len(self.stack) >= self.limit:
            self.stack = self.stack[1:]
        self.stack.append(store_mod.snapshot(store))

    def undo(self, store):
        if not self.stack:
            return False
        snap = self.stack.pop()
        store_mod.restore(store, snap)
        return True

    def depth(self):
        return len(self.stack)


def cmd_undo(store, hist):
    if not hist.undo(store):
        return ["ERR UNDO_EMPTY"]
    return ["OK UNDO"]
