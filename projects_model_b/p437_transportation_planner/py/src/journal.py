"""Transaction journal: snapshot recording and last-k rollback replay."""

MAX_N = 1000


class JournalLog:
    """Append-only stack of registry snapshots, newest last."""

    def __init__(self):
        self.entries = []

    def depth(self):
        """Number of undoable transactions."""
        return len(self.entries)

    def record(self, label, state, keep=512):
        """Push a pre-mutation snapshot, trimming the oldest beyond `keep`."""
        self.entries.append((label, state))
        if len(self.entries) > keep:
            self.entries.pop(0)

    def peek_state(self):
        """Most recent snapshot state, or None when empty."""
        if not self.entries:
            return None
        return self.entries[-1][1]

    def undo(self, n):
        """Replay back n transactions; return (state, err, actual)."""
        depth = len(self.entries)
        if depth == 0:
            return None, "EMPTY", 0
        if n < 1 or n > MAX_N:
            return None, "BAD_VALUE", 0
        if n > depth:
            return None, "BAD_ARG", 0
        index = depth - n
        state = self.entries[index][1]
        del self.entries[index:]
        return state, None, n

    def labels(self):
        """Transaction labels newest first, used by diagnostics."""
        result = []
        for entry in reversed(self.entries):
            result.append(entry[0])
        return result
