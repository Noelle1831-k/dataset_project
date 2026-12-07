"""Bounded transaction snapshot log and deterministic rollback replay."""

from lexer import ProtocolError

MAX_SNAPSHOTS = 100


class JournalLog:
    """Stores full registry snapshots taken before successful mutations."""

    def __init__(self):
        self._snapshots = []

    def capture(self, registry):
        """Record the pre-mutation state, dropping the oldest excess entry."""
        self._snapshots.append(registry.snapshot())
        if len(self._snapshots) > MAX_SNAPSHOTS:
            del self._snapshots[0]

    def depth(self):
        """Number of available restore points."""
        return len(self._snapshots)

    def rollback(self, registry, steps):
        """Restore the newest N snapshots, or fail without changing state."""
        if not self._snapshots:
            raise ProtocolError("EMPTY")
        if steps > len(self._snapshots):
            raise ProtocolError("HISTORY")
        saved = self._snapshots[-steps]
        del self._snapshots[-steps:]
        registry.restore(saved)
        return steps
