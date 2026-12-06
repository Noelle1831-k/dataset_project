"""Reversible action stack: recording and inverse state replay."""

STACK_LIMIT = 500


class History:
    """Bounded LIFO stack of (kind, snapshot) action records."""

    def __init__(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def push(self, kind, trip):
        snapshot = dict(trip)
        self.entries.append((kind, snapshot))
        if len(self.entries) > STACK_LIMIT:
            trim = len(self.entries) - STACK_LIMIT
            self.entries = self.entries[trim:]

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def undo(self, store):
        """Replay the inverse action; returns (affected_id, error_code)."""
        entry = self.pop()
        if entry is None:
            return None, "ERR EMPTY"
        kind, snapshot = entry
        tid = snapshot["id"]
        if kind == "ADD":
            store.remove(tid)
            return tid, None
        store.put(dict(snapshot))
        return tid, None

    def clear(self):
        self.entries = []
