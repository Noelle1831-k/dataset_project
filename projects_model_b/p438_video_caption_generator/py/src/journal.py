"""Per-mutation snapshots supporting newest-first rollback replay."""


class JournalLog:
    """Records enough information to invert each successful mutation."""

    def __init__(self):
        self._entries = []

    def record(self, entry):
        self._entries.append(entry)

    def depth(self):
        return len(self._entries)

    def peek(self):
        if not self._entries:
            return None
        return self._entries[-1]

    def rollback(self, steps, inverse):
        """Replay inverse snapshots and discard the replayed history."""
        if steps < 0 or steps > len(self._entries):
            return None, "RANGE"
        applied = 0
        while applied < steps:
            entry = self._entries.pop()
            problem = inverse(entry)
            if problem is not None:
                return None, problem
            applied += 1
        return applied, None

    def clear(self):
        self._entries = []

    def entries(self):
        return list(self._entries)
