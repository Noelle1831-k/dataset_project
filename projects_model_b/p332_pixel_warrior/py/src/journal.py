"""Append-only snapshot journal supporting deterministic rollback."""


class JournalLog:
    """Stores pre-mutation snapshots; one entry per successful mutation."""

    def __init__(self):
        self._entries = []

    def clear(self):
        """Forget all history, as a fresh INIT does."""
        self._entries = []

    def size(self):
        """Number of replayable snapshots."""
        return len(self._entries)

    def record(self, state, items):
        """Deep-copy state and enemies before a mutation lands."""
        state_copy = dict(state)
        state_copy["upgrades"] = dict(state["upgrades"])
        self._entries.append({"state": state_copy, "items": [dict(e) for e in items]})

    def rollback(self, steps):
        """Restore the snapshot `steps` mutations back; None when impossible."""
        if steps < 1 or steps > len(self._entries):
            return None
        index = len(self._entries) - steps
        snapshot = self._entries[index]
        del self._entries[index:]
        return snapshot
