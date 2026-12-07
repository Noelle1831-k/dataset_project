"""Snapshot journal supporting exact multi-step rollback."""

from domain import restore_snapshot, snapshot_of


class JournalLog:
    """Bounded stack of pre-mutation snapshots."""

    def __init__(self, capacity=256):
        """Create a journal that retains at most capacity frames."""
        self._frames = []
        self._capacity = capacity

    def record(self, envelopes, alerts):
        """Push the pre-mutation state, evicting the oldest frame if full."""
        while len(self._frames) >= self._capacity:
            self._frames.pop(0)
        self._frames.append(snapshot_of(envelopes, alerts))

    def depth(self):
        """Number of undo frames currently available."""
        return len(self._frames)

    def reset(self):
        """Drop every frame, used when the engine restarts."""
        self._frames = []

    def can_undo(self, steps):
        """True when steps fits inside the retained frame window."""
        return 1 <= steps <= len(self._frames)

    def rollback(self, steps):
        """Undo steps mutations; return (envelopes, alerts, ok)."""
        if not self.can_undo(steps):
            return None, None, False
        target = len(self._frames) - steps
        snap = self._frames[target]
        self._frames = self._frames[:target]
        envelopes, alerts = restore_snapshot(snap)
        return envelopes, alerts, True
