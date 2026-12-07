"""Undo stack storing full repository snapshots before each state change."""

class History:
    """LIFO journal of (command label, store snapshot) pairs."""

    def __init__(self):
        self.stack = []

    def push(self, label, store):
        self.stack.append((label, store.snapshot()))

    def size(self):
        return len(self.stack)

    def clear(self):
        while self.stack:
            self.stack.pop()

    def peek(self):
        """Return the label of the next undoable action without popping."""
        if not self.stack:
            return None
        label, _snap = self.stack[-1]
        return label

    def labels(self):
        """List recorded action labels from oldest to newest."""
        names = []
        for label, _snap in self.stack:
            names.append(label)
        return names

    def undo(self, store):
        if not self.stack:
            return None
        label, snap = self.stack.pop()
        store.restore(snap)
        return label
