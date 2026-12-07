"""Mutation history and snapshot replay support."""


class JournalLog:
    def __init__(self):
        self.snapshots = []

    def __len__(self):
        return len(self.snapshots)

    def empty(self):
        return len(self.snapshots) == 0

    def record(self, snapshot):
        self.snapshots.append(dict(snapshot))

    def latest(self):
        return self.snapshots[-1] if self.snapshots else None

    def rewind(self, count):
        actual = min(count, len(self.snapshots))
        if actual <= 0:
            return 0, None
        target = self.snapshots[-actual]
        del self.snapshots[-actual:]
        return actual, target

    def depth(self):
        return len(self.snapshots)
