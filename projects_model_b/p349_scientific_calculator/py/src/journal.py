"""Undo journal containing detached registry snapshots."""


class JournalError(Exception):
    """Rollback range failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class JournalLog:
    """LIFO snapshot store used by state-changing commands."""

    def __init__(self):
        self.snapshots = []
        self.total_rollbacks = 0

    def capture(self, registry):
        """Record the current state immediately before a mutation."""
        self.snapshots.append(registry.export_state())

    def depth(self):
        return len(self.snapshots)

    def rollback(self, registry, steps):
        """Restore the state preceding the last `steps` mutations."""
        if steps <= 0 or steps > len(self.snapshots):
            raise JournalError("RANGE")
        restored = None
        for _ in range(steps):
            restored = self.snapshots.pop()
        if restored is not None:
            registry.import_state(restored)
        self.total_rollbacks += steps
        return steps
