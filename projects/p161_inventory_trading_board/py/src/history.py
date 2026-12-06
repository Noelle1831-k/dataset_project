"""Undo stack built from complete board snapshots."""

from parser import bounded


class History:
    """Store one state snapshot per successful mutation."""

    def __init__(self):
        self.snapshots = []

    def clear(self):
        self.snapshots = []

    def record(self, board):
        self.snapshots.append(board.snapshot())

    def depth(self):
        return len(self.snapshots)

    def undo(self, board, args):
        if len(args) != 1:
            return "ERR ARG"
        count = bounded(args[0], 0, 1000000)
        if count is None:
            return "ERR ARG"
        if count > self.depth():
            return "ERR RANGE"
        steps = 0
        while steps < count:
            snap = self.snapshots.pop()
            board.restore(snap)
            steps += 1
        return "OK UNDO %d" % count
