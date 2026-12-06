"""Undo stack that records inverse state transitions for Headlinr."""

MAX_HISTORY = 1000

KIND_ADD = "ADD"
KIND_DEL = "DEL"
KIND_UPDATE = "UPDATE"
KIND_BOOK = "BOOK"
KIND_PREF = "PREF"
KIND_DROP = "DROP"


class Record:
    """A single reversible transition with its captured inverse payload."""

    def __init__(self, kind, payload):
        self.kind = kind
        self.payload = payload

    def label(self):
        return self.kind


class History:
    """Bounded LIFO log of reversible operations."""

    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def push(self, record):
        self.entries.append(record)
        if len(self.entries) > MAX_HISTORY:
            self.entries.pop(0)
        return True

    def can_undo(self):
        return len(self.entries) > 0

    def pop_one(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def take(self, count):
        """Pop up to count records, newest first; returns the popped list."""
        taken = []
        step = 0
        while step < count and self.entries:
            taken.append(self.entries.pop())
            step += 1
        return taken

    def peek_kind(self):
        if not self.entries:
            return ""
        return self.entries[-1].kind
