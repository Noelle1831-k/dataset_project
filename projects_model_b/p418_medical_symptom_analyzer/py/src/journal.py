"""Pre-mutation snapshot journal supporting bounded replay."""
from domain import JOURNAL_CAP


class JournalLog:
    """Keeps at most JOURNAL_CAP snapshots of state before a mutation."""

    def __init__(self):
        self._frames = []

    def depth(self):
        return len(self._frames)

    def record(self, registry):
        self._frames.append(registry.snapshot())
        if len(self._frames) > JOURNAL_CAP:
            del self._frames[0]

    def rollback(self, registry, steps):
        """Restore the state preceding `steps` mutations, return applied count."""
        if not self._frames or steps <= 0:
            return 0
        applied = min(steps, len(self._frames))
        frame = self._frames[-applied]
        del self._frames[-applied:]
        registry.restore(frame)
        return applied

    def clear(self):
        self._frames = []
