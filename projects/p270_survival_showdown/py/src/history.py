"""Bounded undo stack that stores whole-world snapshots."""

from parser import CmdError
from store import clone_state

DEPTH = 64


class History:
    """LIFO rollback buffer with a hard depth cap."""

    def __init__(self):
        self.stack = []

    def clear(self):
        self.stack = []

    def record(self, state):
        self.stack.append(clone_state(state))
        while len(self.stack) > DEPTH:
            self.stack.pop(0)

    def drop_last(self):
        if len(self.stack) > 0:
            self.stack.pop()

    def depth(self):
        return len(self.stack)

    def undo(self, state):
        if len(self.stack) == 0:
            raise CmdError("NO_UNDO")
        snapshot = self.stack.pop()
        return snapshot


def undo_line(state):
    return "UNDO ok tick=%d enemies=%d hp=%d" % (state.tick, state.count(), state.hp)
