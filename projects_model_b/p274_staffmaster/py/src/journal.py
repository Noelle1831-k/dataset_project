"""Undo journal storing immutable workforce snapshots."""


class JournalLog:
    def __init__(self):
        self._snapshots = []
        self._revisions = 0

    def clear(self):
        self._snapshots = []
        self._revisions = 0

    def record(self, snapshot):
        self._snapshots.append(snapshot)
        self._revisions += 1
        if len(self._snapshots) > 50:
            self._snapshots.pop(0)

    def size(self):
        return len(self._snapshots)

    def rewind(self, steps):
        if steps < 1 or steps > len(self._snapshots):
            return None
        index = len(self._snapshots) - steps
        target = self._snapshots[index]
        self._snapshots = self._snapshots[:index]
        return target

    def revisions(self):
        return self._revisions
