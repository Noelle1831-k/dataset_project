"""Append-only mutation journal with inverse replay."""


class JournalLog:
    """Bounded history of state changes used by ROLLBACK."""

    MAX_DEPTH = 4096

    def __init__(self):
        self.entries = []

    def record(self, kind, sid, snapshot):
        """Append one inverse-capable record; oldest entries fall off."""
        self.entries.append((kind, sid, snapshot))
        if len(self.entries) > self.MAX_DEPTH:
            del self.entries[0]

    def depth(self):
        return len(self.entries)

    def is_empty(self):
        return not self.entries

    def pop_last(self):
        """Detach the newest record, or None when the log is drained."""
        if not self.entries:
            return None
        return self.entries.pop()

    def kinds(self):
        """Tally of record kinds, oldest first ordering preserved."""
        tally = {"reg": 0, "upd": 0, "rm": 0}
        for kind, _sid, _snap in self.entries:
            if kind in tally:
                tally[kind] += 1
        return tally

    def latest_id(self):
        """Id touched by the most recent record."""
        if not self.entries:
            return None
        return self.entries[-1][1]
