"""Undo stack, action journal and inverse state replay."""

HISTORY_LIMIT = 256


class History:
    """Bounded stack of full dungeon snapshots."""

    def __init__(self):
        self.stack = []
        self.journal = []

    def clear(self):
        """Drop every recorded snapshot and journal label."""
        self.stack = []
        self.journal = []

    def size(self):
        """Number of snapshots currently available for undo."""
        return len(self.stack)

    def push(self, label, snap):
        """Record the pre-mutation snapshot together with its action label."""
        self.stack.append(snap)
        self.journal.append(label)
        while len(self.stack) > HISTORY_LIMIT:
            self.stack.pop(0)
            self.journal.pop(0)

    def pop(self):
        """Remove and return the newest snapshot, or None when empty."""
        if len(self.stack) == 0:
            return None
        snap = self.stack.pop()
        if len(self.journal) > 0:
            self.journal.pop()
        return snap

    def labels(self):
        """Return a copy of the recorded action journal."""
        return list(self.journal)


def undo(store, hist):
    """Replay the inverse of the latest mutation, if any."""
    snap = hist.pop()
    if snap is None:
        return ["ERR UNDO"]
    store.restore(snap)
    return ["OK UNDO " + str(hist.size())]
