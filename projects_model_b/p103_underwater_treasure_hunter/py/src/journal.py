"""Snapshot transaction log with deterministic rollback replay."""
import copy


class JournalLog:
    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def record(self, state):
        """Store a deep snapshot immediately before a mutation."""
        self.entries.append(copy.deepcopy(state))

    def size(self):
        return len(self.entries)

    def restore(self, steps):
        """Pop snapshots and return the state preceding the undone actions."""
        if not self.entries:
            return None, "EMPTY"
        if steps > len(self.entries):
            return None, "STEPS"
        target = None
        for _ in range(steps):
            target = self.entries.pop()
        return target, None

    def mark(self, state):
        """Record and return the new history depth."""
        self.record(state)
        return len(self.entries)
