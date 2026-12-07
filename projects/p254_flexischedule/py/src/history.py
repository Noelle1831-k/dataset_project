"""Undo stack recording snapshots of prior state."""

class History:
    def __init__(self):
        self.entries = []
        self.depth_limit = 64

    def is_full(self):
        return len(self.entries) >= self.depth_limit

    def push(self, cmd, store):
        if self.is_full():
            self.entries.pop(0)
        snap = store.snapshot()
        self.entries.append((cmd, snap))

    def empty(self):
        return len(self.entries) == 0

    def undo(self, store):
        if self.empty():
            return "ERR E_EMPTY"
        cmd, snap = self.entries.pop()
        store.restore(snap)
        return "OK %s" % cmd

    def depth(self):
        return len(self.entries)
