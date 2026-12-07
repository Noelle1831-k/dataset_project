"""Snapshot journal used for deterministic rollback of successful changes."""


class Journal:
    def __init__(self):
        self.snapshots = []

    def depth(self):
        return len(self.snapshots)

    def capture(self, registry):
        self.snapshots.append(registry.clone())

    def can_undo(self, steps):
        if not self.snapshots:
            return "EMPTY"
        if steps is None or steps < 1 or steps > len(self.snapshots):
            return "RANGE"
        return None

    def undo(self, registry, steps):
        code = self.can_undo(steps)
        if code is not None:
            return code
        target = self.snapshots[-steps]
        registry.restore(target)
        del self.snapshots[-steps:]
        return None

    def clear(self):
        self.snapshots = []

    def last_size(self):
        if not self.snapshots:
            return 0
        return self.snapshots[-1].athlete_count() + self.snapshots[-1].record_count()
