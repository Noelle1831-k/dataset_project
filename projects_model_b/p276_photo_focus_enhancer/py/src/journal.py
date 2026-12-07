"""Bounded snapshot journal backing the rollback command."""

from domain import JOURNAL_LIMIT


class JournalLog:
    """Per-asset stack of pre-enhancement sample snapshots."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self._frames = {}
        self._limit = limit
        self.records = 0

    def record(self, ident, samples):
        """Push a snapshot, evicting the oldest frame beyond the cap."""
        frames = self._frames.setdefault(ident, [])
        frames.append(list(samples))
        if len(frames) > self._limit:
            frames.pop(0)
        self.records += 1
        return len(frames)

    def depth(self, ident):
        return len(self._frames.get(ident, []))

    def undo(self, ident, steps):
        """Pop steps frames and return the restored snapshot, or None."""
        frames = self._frames.get(ident, [])
        if not frames or steps < 1 or steps > len(frames):
            return None
        snapshot = None
        for _ in range(steps):
            snapshot = frames.pop()
        self.records += steps
        return snapshot

    def forget(self, ident):
        """Drop all history for a deleted asset."""
        if ident in self._frames:
            del self._frames[ident]
            return True
        return False
