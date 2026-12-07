"""Transaction history: snapshot recording plus backwards rollback replay."""

MAX_HISTORY = 4096


class JournalLog:
    """Bounded deque of mutation pre-images."""

    def __init__(self):
        self._entries = []

    def record(self, op, rows):
        """Store the pre-image of a mutation under its verb label."""
        if len(self._entries) >= MAX_HISTORY:
            self._entries.pop(0)
        self._entries.append({"op": op, "rows": rows})

    def depth(self):
        return len(self._entries)

    def replay(self, steps):
        """Drop the last `steps` entries and return their oldest pre-image."""
        rows = self._entries[-steps]["rows"]
        del self._entries[-steps:]
        return rows

    def tally(self):
        """Per-verb mutation counts, used by audit style reporting."""
        counts = {}
        for entry in self._entries:
            counts[entry["op"]] = counts.get(entry["op"], 0) + 1
        return counts

    def last_op(self):
        """Verbatim label of the newest entry, or `none` when empty."""
        if not self._entries:
            return "none"
        return self._entries[-1]["op"]
