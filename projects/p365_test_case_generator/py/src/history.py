"""Undo stack holding whole-store snapshots plus action labels."""
from store import MAX_HISTORY


class History:
    def __init__(self):
        self.stack = []
        self.labels = []

    def depth(self):
        return len(self.stack)

    def push(self, store, label):
        self.stack.append(store.clone())
        self.labels.append(label)
        if len(self.stack) > MAX_HISTORY:
            self.stack.pop(0)
            self.labels.pop(0)
        return len(self.stack)

    def undo(self, current):
        if not self.stack:
            return None
        restored = self.stack.pop()
        if self.labels:
            self.labels.pop()
        if restored is None:
            return current.clone()
        return restored

    def last_label(self):
        if not self.labels:
            return "-"
        return self.labels[-1]

    def reset(self):
        self.stack = []
        self.labels = []
