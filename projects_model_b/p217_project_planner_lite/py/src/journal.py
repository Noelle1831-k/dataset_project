"""Bounded snapshot journal providing deterministic rollback replay."""
from collections import deque

from domain import MAX_JOURNAL


class JournalLog:
    """FIFO-trimmed stack of pre-mutation snapshots."""

    def __init__(self):
        self._entries = deque()

    def push(self, registry, tick):
        """Record the state that existed immediately before a mutation."""
        self._entries.append({"tick": tick, "tasks": registry.snapshot()})
        while len(self._entries) > MAX_JOURNAL:
            self._entries.popleft()

    def size(self):
        return len(self._entries)

    def peek_tick(self):
        if not self._entries:
            return None
        return self._entries[-1]["tick"]

    def rollback(self, registry, count):
        """Restore up to count snapshots; report how many were consumed."""
        restored = 0
        tick = None
        while restored < count and self._entries:
            entry = self._entries.pop()
            registry.restore(entry["tasks"])
            tick = entry["tick"]
            restored += 1
        return restored, tick
