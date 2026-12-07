"""Transaction journal recording inverse snapshots for ROLLBACK."""

MAX_ENTRIES = 4096


class JournalLog:
    """Bounded LIFO history of mutating operations."""

    def __init__(self):
        self.entries = []
        self.pushes = 0
        self.pops = 0

    def push(self, op, payload):
        """Record an inverse payload; False when the journal is full."""
        if len(self.entries) >= MAX_ENTRIES:
            return False
        self.entries.append((op, payload))
        self.pushes += 1
        return True

    def pop(self):
        """Remove and return the newest (op, payload), or None."""
        if not self.entries:
            return None
        self.pops += 1
        return self.entries.pop()

    def depth(self):
        """Number of undoable mutations currently held."""
        return len(self.entries)

    def clear(self):
        """Drop all history and reset counters."""
        self.entries = []
        self.pushes = 0
        self.pops = 0
