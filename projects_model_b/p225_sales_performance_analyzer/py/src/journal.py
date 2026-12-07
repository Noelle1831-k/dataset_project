"""Transaction history with snapshot capture and rollback replay."""

from lexer import LexError, decode_int


class JournalEntry:
    """One recorded mutation together with the state preceding it."""

    def __init__(self, seq, kind, target, snapshot):
        self.seq = seq
        self.kind = kind
        self.target = target
        self.snapshot = snapshot

    def describe(self):
        """Compact debug rendering, used by ROLLBACK reporting."""
        return "%d:%s:%s" % (self.seq, self.kind, self.target)


class JournalLog:
    """Append-only log that can rewind to a stored snapshot."""

    def __init__(self, capacity=1024):
        self._entries = []
        self._capacity = capacity
        self._seq = 0

    def record(self, kind, target, snapshot):
        """Append a mutation, trimming the oldest entry when saturated."""
        self._seq += 1
        entry = JournalEntry(self._seq, kind, target, snapshot)
        self._entries.append(entry)
        if len(self._entries) > self._capacity:
            self._entries.pop(0)
        return entry

    def depth(self):
        """Number of replayable mutations."""
        return len(self._entries)

    def seq(self):
        """Sequence number of the most recent mutation."""
        return self._entries[-1].seq if self._entries else 0

    def last(self, count):
        """Most recent `count` entries in chronological order."""
        if count <= 0:
            return []
        return self._entries[-count:]

    def parse_depth(self, fields):
        """Decode the `n=` argument of ROLLBACK."""
        if "n" not in fields or len(fields) != 1:
            raise LexError("ERR BAD_ARG", "n")
        return decode_int(fields["n"], 1, 50, "n")

    def rollback(self, steps):
        """Discard the last `steps` mutations and return the pre-state snapshot."""
        if not self._entries:
            raise LexError("ERR EMPTY", "journal")
        if steps > len(self._entries):
            raise LexError("ERR BAD_ARG", "depth")
        cut = len(self._entries) - steps
        snapshot = self._entries[cut].snapshot
        del self._entries[cut:]
        self._seq = self._entries[-1].seq if self._entries else 0
        return snapshot, steps, self._seq
