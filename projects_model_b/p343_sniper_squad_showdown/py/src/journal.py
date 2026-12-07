"""Transaction journal with bounded history and replay."""

from lexer import MAX_STEPS

JOURNAL_CAP = 512


class JournalLog:
    """Ring-trimmed command history used by REPLAY."""

    def __init__(self, capacity=JOURNAL_CAP):
        self._entries = []
        self._capacity = capacity
        self._seq = 0

    def size(self):
        """Number of retained entries."""
        return len(self._entries)

    def record(self, command, arg):
        """Append one accepted command, trimming the oldest when full."""
        self._seq += 1
        self._entries.append((self._seq, command, arg))
        if len(self._entries) > self._capacity:
            self._entries.pop(0)

    def tail(self, steps):
        """Return the last `steps` entries, clamped to the retained window."""
        if steps > MAX_STEPS:
            steps = MAX_STEPS
        if steps <= 0 or not self._entries:
            return []
        if steps >= len(self._entries):
            return list(self._entries)
        return self._entries[len(self._entries) - steps:]

    def snapshot(self):
        """Immutable copy for external inspection."""
        return tuple(self._entries)
