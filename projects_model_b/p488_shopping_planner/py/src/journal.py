"""Snapshot journal and deterministic rollback replay."""

from lexer import LexError


class JournalLog:
    """Stores pre-mutation registry states in chronological order."""
    def __init__(self):
        self._frames = []

    def record(self, snapshot):
        self._frames.append(dict(snapshot))

    def size(self):
        return len(self._frames)

    def rollback(self, snapshot, steps):
        """Restore the oldest snapshot in the replayed suffix."""
        if not self._frames:
            raise LexError("EMPTY")
        if steps < 1:
            raise LexError("ARG")
        applied = len(self._frames) if steps > len(self._frames) else steps
        position = len(self._frames) - applied
        restored = dict(self._frames[position])
        del self._frames[position:]
        return restored, applied
