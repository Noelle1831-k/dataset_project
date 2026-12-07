"""Snapshot history and deterministic rollback replay."""


class JournalLog:
    """Frames are pre-mutation registry snapshots."""

    def __init__(self):
        self._frames = []

    def record(self, action, registry):
        """Record the state immediately before a successful mutation."""
        self._frames.append({"action": action, "state": registry.snapshot()})

    def depth(self):
        """Number of available undo frames."""
        return len(self._frames)

    def rewind(self, registry, steps):
        """Restore up to the requested number of frames."""
        applied = 0
        while applied < steps and self._frames:
            frame = self._frames.pop()
            registry.restore(frame["state"])
            applied += 1
        return applied

    def last_action(self):
        """Peek at the most recent frame action without consuming it."""
        if not self._frames:
            return "NONE"
        return self._frames[-1]["action"]
