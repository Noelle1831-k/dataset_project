from collections import deque

from domain import clone_rows


class JournalLog:
    """Bounded pre-state journal and compact transaction history."""

    def __init__(self, capacity=64):
        self.capacity = capacity
        self.snapshots = deque(maxlen=capacity)
        self.history = deque(maxlen=capacity)

    def record(self, rows, label):
        self.snapshots.append(clone_rows(rows))
        self.history.append(label)

    def is_empty(self):
        return not self.snapshots

    def depth(self):
        return len(self.snapshots)

    def rewind(self, steps):
        actual = min(steps, len(self.snapshots))
        restored = None
        for _ in range(actual):
            restored = self.snapshots.pop()
            if self.history:
                self.history.pop()
        return actual, restored if restored is not None else []
