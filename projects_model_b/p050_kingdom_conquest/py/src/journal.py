"""Snapshot journal used for deterministic UNDO replay."""

import domain


class JournalLog:
    """Bounded stack of pre-command snapshots with operation labels."""

    def __init__(self, limit=200):
        self.limit = limit
        self._entries = []

    def record(self, op, state):
        """Store a deep copy of the state before a mutating command runs."""
        if len(self._entries) >= self.limit:
            self._entries.pop(0)
        self._entries.append((op, state.clone()))

    def depth(self):
        return len(self._entries)

    def rollback(self):
        """Return (op, snapshot) for the latest command, or None when empty."""
        if not self._entries:
            return None
        op, snapshot = self._entries.pop()
        snapshot.undos += 1
        return op, snapshot

    def replay_labels(self):
        return [entry[0] for entry in self._entries]

    def last_snapshot(self):
        if not self._entries:
            return None
        return self._entries[-1][1].clone()

    def clear(self):
        self._entries = []

    def restore(self, snapshot):
        """Rebuild a detached snapshot so callers cannot mutate journal state."""
        return snapshot.clone()
