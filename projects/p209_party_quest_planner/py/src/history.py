"""Bounded snapshot history and the undo command."""
import store


class History:
    """Stack of whole-world snapshots used by the rollback command."""

    def __init__(self):
        self.stack = []

    def push(self, state):
        if len(self.stack) >= store.MAX_HISTORY:
            self.stack.pop(0)
        self.stack.append(state.snapshot())

    def undo(self, state):
        if not self.stack:
            return False
        state.restore(self.stack.pop())
        return True

    def depth(self):
        return len(self.stack)


def cmd_undo(state, hist, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    if not hist.undo(state):
        return ["ERR EMPTY_HISTORY"]
    return ["OK UNDO TICK %d" % state.tick]
