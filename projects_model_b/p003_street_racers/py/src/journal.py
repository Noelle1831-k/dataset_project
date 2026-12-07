"""Bounded transaction journal with full-state snapshot replay."""


class JournalLog:
    """Keeps recent pre-mutation snapshots for deterministic UNDO."""

    LIMIT = 64

    def __init__(self):
        self.snapshots = []

    def clear(self):
        self.snapshots = []

    def size(self):
        return len(self.snapshots)

    def record(self, label, state):
        if len(self.snapshots) >= self.LIMIT:
            self.snapshots.pop(0)
        self.snapshots.append({"label": label, "state": state})

    def undo(self, registry):
        if not self.snapshots:
            return None
        entry = self.snapshots.pop()
        registry.restore(entry["state"])
        return entry["label"]
