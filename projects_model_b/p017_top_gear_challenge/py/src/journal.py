"""Rollback journal storing per-move car snapshots."""

from domain import SNAPSHOT_LIMIT


class JournalLog:
    """Bounded history of snapshots, replayable in reverse order."""

    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def push(self, snap):
        if len(self.entries) >= SNAPSHOT_LIMIT:
            del self.entries[0]
        self.entries.append(snap)

    def size(self):
        return len(self.entries)

    def take_back(self, count):
        if count > len(self.entries):
            return None
        picked = []
        for _ in range(count):
            picked.append(self.entries.pop())
        return picked

    def describe(self):
        return "JOURNAL depth=%d limit=%d" % (len(self.entries), SNAPSHOT_LIMIT)
