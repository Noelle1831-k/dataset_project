"""Snapshot history used to replay and undo successful state mutations."""

from ops import E_RANGE, E_STATE


class Journal:
    """Stores one immutable snapshot after INIT and after each mutation."""

    def __init__(self):
        self.snapshots = []

    def reset(self, engine):
        """Start a fresh linear history with the post-INIT state as baseline."""
        self.snapshots = [engine.snapshot()]

    def record(self, engine):
        """Append the current state after a successful mutation."""
        self.snapshots.append(engine.snapshot())

    def history_size(self):
        return len(self.snapshots) - 1 if self.snapshots else 0

    def rollback(self, engine, steps):
        """Restore the state preceding the newest `steps` mutations."""
        if steps < 1 or steps >= len(self.snapshots):
            return False, E_RANGE
        target = len(self.snapshots) - steps - 1
        engine.restore(self.snapshots[target])
        self.snapshots = self.snapshots[: target + 1]
        return True, None

    def guard(self):
        """Report whether a baseline exists for rollback calls."""
        return E_STATE if not self.snapshots else None
