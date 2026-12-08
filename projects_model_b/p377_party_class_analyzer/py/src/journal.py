"""Bounded undo journal and inverse-operation replay."""

from collections import deque

JOURNAL_LIMIT = 64


class JournalLog:
    """Stores (kind, before, after) records newest-last."""

    def __init__(self):
        self._records = deque(maxlen=JOURNAL_LIMIT)
        self.seq = 0

    def record(self, kind, before, after):
        """Append one successful mutation and bump the sequence number."""
        self.seq += 1
        self._records.append((kind, before, after))
        return self.seq

    def depth(self):
        """Number of replayable records still available."""
        return len(self._records)

    def is_empty(self):
        """True when nothing can be undone."""
        return len(self._records) == 0

    def peek(self):
        """Kind of the newest record, or '-' when empty."""
        if not self._records:
            return "-"
        return self._records[-1][0]

    def undo(self, registry, steps):
        """Replay up to `steps` inverse operations; returns (count, last_kind)."""
        done = 0
        last = "-"
        while done < steps and self._records:
            kind, before, after = self._records.pop()
            if kind == "REGISTER":
                registry.discard(after.ident)
            elif kind == "UPDATE":
                registry.replace(before)
            elif kind == "REMOVE":
                registry.restore(before)
            done += 1
            last = kind
        return done, last

    def clear(self):
        """Forget all history (used when the roster becomes empty)."""
        self._records.clear()
        self.seq = 0
