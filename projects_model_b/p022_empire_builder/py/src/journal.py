"""Transaction journal storing pre-mutation snapshots for rollback."""
MAX_HISTORY = 64

class JournalLog:
    """Bounded stack of labelled snapshots."""
    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def record(self, snapshot, action):
        self.entries.append({"action": action, "state": snapshot})
        if len(self.entries) > MAX_HISTORY:
            del self.entries[0]

    def count(self):
        return len(self.entries)

    def take(self, steps):
        if steps < 1 or steps > len(self.entries):
            return None
        target = len(self.entries) - steps
        snap = self.entries[target]["state"]
        del self.entries[target:]
        return snap

    def labels(self):
        result = []
        for item in self.entries:
            result.append(item["action"])
        return result
