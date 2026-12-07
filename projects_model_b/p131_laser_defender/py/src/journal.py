"""Snapshot journal and human-readable transaction history."""

from domain import MAX_SNAPSHOTS


class Journal:
    """Rollback stack plus a bounded recent-event ring."""

    def __init__(self):
        self.snapshots = []
        self.notes = []

    def push(self, snapshot):
        self.snapshots.append(snapshot)
        if len(self.snapshots) > MAX_SNAPSHOTS:
            self.snapshots.pop(0)

    def rollback(self, state, count):
        if not self.snapshots:
            return None, 0
        actual = min(count, len(self.snapshots))
        restored = state
        for _ in range(actual):
            restored = self.snapshots.pop()
        restored.undo_ops += 1
        self.note("UNDO steps=%d" % actual)
        return restored, actual

    def note(self, text):
        self.notes.append(text)
        if len(self.notes) > 40:
            self.notes.pop(0)

    def recent(self, limit=4):
        if not self.notes:
            return ["LOG entries=0"]
        tail = self.notes[-limit:]
        return ["LOG entry=%s" % item for item in tail]
