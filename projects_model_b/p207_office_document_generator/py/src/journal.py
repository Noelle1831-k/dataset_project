"""Rollback journal: snapshot recording and replay."""

from domain import decode_snapshot


class JournalLog:
    """LIFO stack of full registry snapshots taken before each mutation."""

    def __init__(self):
        self._entries = []

    def record(self, snapshot):
        self._entries.append(snapshot)

    def depth(self):
        return len(self._entries)

    def replay(self, steps):
        """Pop up to `steps` snapshots and return the last restored state."""
        if not self._entries:
            return None
        applied = 0
        state = None
        while applied < steps and self._entries:
            state = decode_snapshot(self._entries.pop())
            applied += 1
        return applied, state
