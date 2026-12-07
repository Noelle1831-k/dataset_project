"""Transaction journal holding pre-mutation snapshots for rollback replay."""

from lexer import LexError


class JournalLog:
    """Append-only stack of canvas snapshots taken before each mutation."""

    def __init__(self):
        self.entries = []

    def record(self, snapshot):
        """Push the state observed immediately before a mutation."""
        self.entries.append(snapshot)

    def depth(self):
        return len(self.entries)

    def peek(self):
        if not self.entries:
            return None
        return self.entries[-1]

    def revisions(self):
        """Revision numbers of every recorded pre-state, oldest first."""
        return [entry["rev"] for entry in self.entries]

    def rollback(self, count):
        """Drop up to `count` entries and return the oldest removed snapshot."""
        if not self.entries:
            raise LexError("EMPTY")
        if count < 1:
            raise LexError("BAD_ARG")
        take = count if count < len(self.entries) else len(self.entries)
        base = self.entries[-take]
        del self.entries[-take:]
        return base, take

    def reset(self):
        """Forget all history, used when a caller wants a clean canvas."""
        self.entries = []
