"""Bounded full-state snapshot stack used for rollback."""

HISTORY_LIMIT = 64


class History:
    def __init__(self):
        self.snapshots = []

    def reset(self):
        self.snapshots = []

    def size(self):
        return len(self.snapshots)

    def record(self, state):
        self.snapshots.append(state.clone())
        if len(self.snapshots) > HISTORY_LIMIT:
            self.snapshots.pop(0)

    def undo(self, steps):
        if steps < 1 or steps > len(self.snapshots):
            return None
        restored = None
        count = 0
        while count < steps:
            restored = self.snapshots.pop()
            count += 1
        return restored


def create_history():
    return History()
