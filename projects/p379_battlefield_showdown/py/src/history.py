"""Snapshot stack powering deterministic multi-step rollback."""

from parser import parse_ranged

MAX_DEPTH = 256


class History:
    """Bounded stack of full battlefield snapshots."""

    def __init__(self, limit=MAX_DEPTH):
        self.limit = limit
        self.stack = []

    def record(self, arena):
        self.stack.append(arena.snapshot())
        if len(self.stack) > self.limit:
            self.stack.pop(0)

    def depth(self):
        return len(self.stack)

    def clear(self):
        self.stack = []

    def undo(self, arena, count):
        """Restore `count` snapshots (clamped) and report how many were restored."""
        if not self.stack:
            return -1
        restored = 0
        chosen = None
        while restored < count and self.stack:
            chosen = self.stack.pop()
            restored += 1
        if chosen is not None:
            arena.restore(chosen)
        return restored


def cmd_undo(arena, history, tokens):
    if not arena.initialized:
        return ["ERR NO_STATE"]
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    ok, count = parse_ranged(tokens[1], 1, MAX_DEPTH)
    if not ok:
        return ["ERR ARG"]
    if history.depth() == 0:
        return ["ERR NO_HISTORY"]
    restored = history.undo(arena, count)
    return ["OK UNDO " + str(count) + " " + str(restored)]
