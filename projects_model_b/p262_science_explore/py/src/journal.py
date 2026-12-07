"""Bounded snapshot journal recording every mutating command for replay."""
from collections import deque

MAX_DEPTH = 256


class JournalLog:
    """LIFO journal of pre-mutation snapshots with a bounded retention depth."""

    def __init__(self, depth=MAX_DEPTH):
        self._entries = deque()
        self._limit = depth
        self._seq = 0

    def record(self, action, sid, snapshot):
        """Push the state captured just before a mutation."""
        self._seq += 1
        self._entries.append({
            "seq": self._seq,
            "action": action,
            "sid": sid,
            "snapshot": snapshot,
        })
        while len(self._entries) > self._limit:
            self._entries.popleft()
        return self._seq

    def depth(self):
        return len(self._entries)

    def last_action(self):
        if not self._entries:
            return "none"
        return self._entries[-1]["action"]

    def peek(self, back=0):
        """Inspect an entry counted from the newest one without popping it."""
        if back < 0 or back >= len(self._entries):
            return None
        return self._entries[len(self._entries) - 1 - back]

    def rollback(self, steps):
        """Pop up to `steps` entries and return the oldest popped snapshot."""
        applied = 0
        restored = None
        while applied < steps and self._entries:
            entry = self._entries.pop()
            restored = entry["snapshot"]
            applied += 1
        return applied, restored

    def clear(self):
        self._entries.clear()
        self._seq = 0
