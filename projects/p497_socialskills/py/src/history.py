"""Undo stack holding pre-action snapshots."""

from store import HISTORY_LIMIT


class History:
    """Bounded stack of (uid, previous snapshot) records."""

    def __init__(self, limit=HISTORY_LIMIT):
        self.limit = limit
        self.records = []

    def depth(self):
        return len(self.records)

    def record(self, uid, snapshot):
        if len(self.records) >= self.limit:
            self.records.pop(0)
        self.records.append((uid, snapshot))

    def undo(self, store, count):
        """Replay inverse states newest first; returns how many were reverted."""
        done = 0
        while done < count and len(self.records) > 0:
            uid, snapshot = self.records.pop()
            store.restore(uid, snapshot)
            done += 1
        return done

    def describe(self):
        """Small diagnostic summary used by the stats report footer."""
        if len(self.records) == 0:
            return "0"
        first = self.records[0][0]
        last = self.records[-1][0]
        return first + ":" + last
