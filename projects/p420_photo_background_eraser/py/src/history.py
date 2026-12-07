"""Undo stack storing pre-mutation canvas snapshots."""

from store import restore, snapshot


class History:
    """Bounded LIFO of snapshots; oldest entries are dropped first."""

    __slots__ = ("limit", "entries")

    def __init__(self, limit):
        self.limit = limit
        self.entries = []

    def push(self, snap):
        self.entries.append(snap)
        while len(self.entries) > self.limit:
            self.entries.pop(0)

    def undo(self):
        if not self.entries:
            return (False, None)
        return (True, self.entries.pop())


def capture(engine):
    """Snapshot the live canvas before a mutating command runs."""
    return snapshot(engine.canvas)


def commit(history, snap):
    history.push(snap)


def rollback(history, engine):
    """Pop one snapshot back into the engine; False when the stack is empty."""
    ok, snap = history.undo()
    if not ok:
        return False
    engine.canvas = restore(snap)
    return True
