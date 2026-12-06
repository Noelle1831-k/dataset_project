"""Undo stack storing full pre-mutation snapshots."""

from parser import parse_positive


class History:
    """Bounded LIFO stack of (command, snapshot) pairs."""

    def __init__(self, limit=4096):
        self.entries = []
        self.limit = limit
        self.applied = 0

    def record(self, store, command):
        snap = store.snapshot()
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        self.entries.append((command, snap))

    def clear(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def undo(self, store, tokens):
        if len(tokens) != 1:
            return ("ERR", ["ERR ARGS"])
        if self.depth() == 0:
            return ("ERR", ["ERR EMPTY"])
        command, snap = self.entries.pop()
        store.restore(snap)
        self.applied += 1
        return ("OK", ["OK UNDO " + command])
