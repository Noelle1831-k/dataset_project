"""Per-profile mutation journal and deterministic rollback replay."""
from lexer import LexError


class Journal:
    """Stores pre-mutation snapshots, newest last, separately per profile."""

    def __init__(self):
        self.history = {}

    def push(self, uid, snapshot):
        self.history.setdefault(uid, []).append(snapshot)

    def depth(self, uid):
        return len(self.history.get(uid, []))

    def rollback(self, uid, steps):
        entries = self.history.get(uid, [])
        if not entries:
            raise LexError("EMPTY")
        if steps > len(entries):
            raise LexError("RANGE")
        snapshot = entries[-steps]
        del entries[-steps:]
        return snapshot, len(entries)

    def replay(self, uid, steps):
        """Return the snapshot without consuming entries, for inspection/tests."""
        entries = self.history.get(uid, [])
        if not entries or steps > len(entries):
            raise LexError("EMPTY")
        return entries[-steps]
