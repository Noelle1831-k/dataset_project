"""Bounded snapshot stack that records mutations and replays inverses."""

from parser import HISTORY_CAP


class History:
    def __init__(self):
        self.entries = []

    def record(self, command, store):
        if len(self.entries) >= HISTORY_CAP:
            self.entries.pop(0)
        self.entries.append((command, store.snapshot()))

    def undo(self, store):
        if len(self.entries) == 0:
            return None
        command, snapshot = self.entries.pop()
        store.restore(snapshot)
        return command

    def depth(self):
        return len(self.entries)

    def labels(self):
        names = []
        pos = len(self.entries) - 1
        while pos >= 0:
            names.append(self.entries[pos][0])
            pos -= 1
        return names
