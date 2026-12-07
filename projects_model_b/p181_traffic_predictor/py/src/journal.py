"""Snapshot journal used for deterministic multi-step rollback."""


class JournalLog:
    def __init__(self):
        self._frames = []

    def record(self, snapshot):
        self._frames.append(snapshot)

    def depth(self):
        return len(self._frames)

    def rollback(self, steps):
        """Restore the snapshot before the Nth most recent mutation."""
        if steps <= 0:
            return None, 0
        if not self._frames:
            return None, 0
        count = min(steps, len(self._frames))
        target = self._frames[-count]
        del self._frames[-count:]
        return target, count

    def clear(self):
        self._frames = []
