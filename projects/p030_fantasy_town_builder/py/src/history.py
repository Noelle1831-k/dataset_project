"""Bounded snapshot history used by the UNDO command."""
import store


class History:
    def __init__(self):
        self.snapshots = []

    def clear(self):
        self.snapshots = []

    def push(self, snapshot):
        self.snapshots.append(snapshot)
        if len(self.snapshots) > store.MAX_HISTORY:
            self.snapshots.pop(0)

    def undo(self):
        if len(self.snapshots) == 0:
            return None
        return self.snapshots.pop()

    def depth(self):
        return len(self.snapshots)

    def record(self, town):
        """Capture an independent copy before a prospective mutation."""
        return town.clone()

    def commit(self, town, snapshot, success):
        if success:
            self.push(snapshot)
        return success
