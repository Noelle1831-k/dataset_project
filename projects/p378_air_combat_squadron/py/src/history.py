"""Bounded undo stack storing full squadron snapshots."""

HISTORY_LIMIT = 32


class History:
    def __init__(self):
        self.stack = []

    def clear(self):
        self.stack = []

    def push(self, sq):
        """Record a snapshot before a mutation is applied."""
        if len(self.stack) >= HISTORY_LIMIT:
            del self.stack[0]
        self.stack.append(sq.snapshot())

    def depth(self):
        return len(self.stack)

    def undo(self, sq):
        """Restore the newest snapshot, or return None when empty."""
        if len(self.stack) == 0:
            return None
        snap = self.stack.pop()
        sq.restore(snap)
        return snap


def cmd_undo(sq, hist):
    """UNDO — revert the most recent accepted mutation."""
    if not sq.active:
        return "ERR NO_INIT"
    snap = hist.undo(sq)
    if snap is None:
        return "ERR NO_UNDO"
    return "OK UNDO %d %d" % (len(snap["planes"]), snap["credits"])
