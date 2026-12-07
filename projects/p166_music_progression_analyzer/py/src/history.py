"""Undo stack storing full inverse snapshots of mutated tracks."""

from parser import parse_int
from store import MAX_HISTORY


class History:
    """Bounded LIFO of (track id, previous snapshot or None) entries."""

    def __init__(self, limit=MAX_HISTORY):
        self.limit = limit
        self.entries = []

    def depth(self):
        return len(self.entries)

    def record(self, tid, snapshot):
        if self.limit <= 0:
            return
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        copy = snapshot.clone() if snapshot is not None else None
        self.entries.append((tid, copy))

    def rollback(self, store, count):
        applied = 0
        while applied < count and self.entries:
            tid, snapshot = self.entries.pop()
            store.restore(tid, snapshot)
            applied += 1
        return applied


def execute_undo(store, hist, args):
    """Handle `UNDO [n]`, returning the protocol output lines."""
    if len(args) > 1:
        return ["ERR ARG"]
    steps = 1
    if len(args) == 1:
        steps = parse_int(args[0])
        if steps is None or steps < 1 or steps > 64:
            return ["ERR ARG"]
    if hist.depth() == 0:
        return ["ERR NOHIST"]
    applied = hist.rollback(store, steps)
    return ["OK UNDO %d %d" % (applied, hist.depth())]
