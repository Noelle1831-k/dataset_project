"""Undo stack: snapshot push, bounded depth and inverse replay."""

import store

MAX_HISTORY = store.MAX_HISTORY


class History:
    """Bounded stack of whole-state snapshots used for rollback."""

    def __init__(self):
        self.stack = []

    def push(self, state):
        self.stack.append(state.snapshot())
        if len(self.stack) > MAX_HISTORY:
            self.stack.pop(0)

    def undo(self, state):
        if not self.stack:
            return False
        snapshot = self.stack.pop()
        state.restore(snapshot)
        return True

    def depth(self):
        return len(self.stack)

    def clear(self):
        self.stack = []


def undo_command(state, hist, req):
    if not req.arity(1):
        return "ERR SYNTAX"
    if not hist.undo(state):
        return "ERR EMPTY_HISTORY"
    return "OK UNDO %d" % hist.depth()
