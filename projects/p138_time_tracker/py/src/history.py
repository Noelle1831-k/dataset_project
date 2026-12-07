"""Snapshot history stack supporting single-step undo."""

from store import HISTORY_DEPTH


class History:
    def __init__(self):
        self.stack = []

    def push(self, snapshot):
        self.stack.append(snapshot)
        while len(self.stack) > HISTORY_DEPTH:
            self.stack.pop(0)

    def record(self, store):
        self.push(store.snapshot())

    def undo(self, store):
        if not self.stack:
            return (False, "ERR EMPTY")
        snapshot = self.stack.pop()
        store.tasks.clear()
        for tid in snapshot.ids():
            store.tasks[tid] = snapshot.tasks[tid]
        return (True, "OK UNDO")

    def depth(self):
        return len(self.stack)
