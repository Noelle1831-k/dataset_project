"""Bounded snapshot history and deterministic multi-step rollback."""

from parser import parse_int

HISTORY_CAP = 48
UNDO_LIMIT = 64


class History:
    def __init__(self):
        self.stack = []

    def record(self, store):
        if len(self.stack) >= HISTORY_CAP:
            self.stack.pop(0)
        self.stack.append(store.snapshot())

    def depth(self):
        return len(self.stack)

    def undo(self, store, steps):
        applied = 0
        while applied < steps and len(self.stack) > 0:
            snap = self.stack.pop()
            store.restore(snap)
            applied += 1
        return applied


def undo_command(store, hist, args):
    if len(args) != 1:
        return "ERR BAD_ARGS"
    steps = parse_int(args[0])
    if steps is None:
        return "ERR BAD_NUM"
    if steps < 1 or steps > UNDO_LIMIT:
        return "ERR BAD_RANGE"
    applied = hist.undo(store, steps)
    if applied == 0:
        return "ERR NO_HISTORY"
    return "OK UNDO %d" % applied
