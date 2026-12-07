"""Transaction journal of full state snapshots with bounded rollback."""
from domain import MAX_JOURNAL


class JournalLog:
    """Append-only history of (verb, snapshot) transactions."""

    def __init__(self):
        self.entries = []
        self.dropped = 0

    def push(self, verb, snapshot):
        """Record one pre-mutation snapshot, trimming the oldest overflow."""
        self.entries.append({"verb": verb, "state": snapshot})
        while len(self.entries) > MAX_JOURNAL:
            self.entries.pop(0)
            self.dropped += 1

    def size(self):
        """Number of replayable transactions currently retained."""
        return len(self.entries)

    def last_verb(self):
        """Verb of the most recent transaction, or None."""
        if not self.entries:
            return None
        return self.entries[-1]["verb"]

    def rollback(self, n):
        """Restore the state n transactions back and discard those entries."""
        if n < 1 or n > len(self.entries):
            return None
        index = len(self.entries) - n
        snap = self.entries[index]["state"]
        del self.entries[index:]
        return snap

    def clear(self):
        """Forget all history (used by a full reset)."""
        self.entries = []
        self.dropped = 0
