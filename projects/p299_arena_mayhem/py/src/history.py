"""Snapshot-based undo stack and the UNDO command handler."""

from parser import CmdError, parse_bounded, require_arity

HISTORY_LIMIT = 64
MAX_UNDO = 16


class History:
    def __init__(self):
        self.stack = []

    def clear(self):
        self.stack = []

    def push(self, arena):
        if len(self.stack) >= HISTORY_LIMIT:
            del self.stack[0]
        self.stack.append(arena.snapshot())

    def depth(self):
        return len(self.stack)

    def undo(self, arena, n):
        if n < 1 or n > MAX_UNDO or len(self.stack) < n:
            return False
        step = 0
        while step < n:
            snapshot = self.stack.pop()
            arena.restore(snapshot)
            step += 1
        return True


def do_undo(arena, history, args):
    if len(args) > 1:
        raise CmdError("SYNTAX")
    count = 1
    if len(args) == 1:
        count = parse_bounded(args[0], 1, MAX_UNDO)
    if not history.undo(arena, count):
        raise CmdError("NO_UNDO")
    return ["OK UNDO %d %d" % (count, arena.tick)]
