"""Snapshot journal and deterministic rollback replay."""

MAX_SNAPSHOTS = 128


class JournalError(Exception):
    """Rollback failure carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Journal:
    """A bounded stack of immutable registry snapshots."""

    def __init__(self, registry):
        self.snapshots = [registry.export_state()]

    def capture(self, registry):
        """Commit the post-mutation state, trimming ancient snapshots."""
        self.snapshots.append(registry.export_state())
        while len(self.snapshots) > MAX_SNAPSHOTS:
            self.snapshots.pop(0)

    def history(self):
        """Number of undoable, non-base states."""
        return len(self.snapshots) - 1

    def rollback(self, registry, steps):
        """Restore an earlier whole-registry snapshot."""
        available = self.history()
        if available == 0:
            raise JournalError("EMPTY")
        if steps < 1 or steps > available:
            raise JournalError("RANGE")
        for _ in range(steps):
            self.snapshots.pop()
        registry.load_state(self.snapshots[-1])
        return available - steps
