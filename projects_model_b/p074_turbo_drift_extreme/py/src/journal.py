"""Transaction journal with bounded history and snapshot replay."""

from collections import deque


class JournalLog:
    """Stores before-images for the latest mutating operations."""

    def __init__(self, limit=128):
        self._entries = deque()
        self._limit = limit
        self.replayed = 0

    def record(self, kind, ident, state):
        """Append one before-image, dropping the oldest when capacity is reached."""
        entry = {"kind": kind, "id": ident, "state": state}
        self._entries.append(entry)
        if len(self._entries) > self._limit:
            self._entries.popleft()
        return entry

    def pop(self):
        """Remove and return the newest snapshot, or None when history is empty."""
        if not self._entries:
            return None
        return self._entries.pop()

    def depth(self):
        """Current number of replayable transactions."""
        return len(self._entries)

    def clear(self):
        """Discard all undo history; used when a session is reinitialized."""
        self._entries.clear()

    def describe_top(self):
        """Expose the latest transaction kind without consuming it."""
        if not self._entries:
            return "NONE"
        return self._entries[-1]["kind"]
