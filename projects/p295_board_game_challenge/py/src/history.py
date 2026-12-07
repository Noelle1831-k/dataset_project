"""Bounded undo stack capturing full board snapshots before each action."""

from store import clone_state
from store import restore_state

HISTORY_CAP = 256


class History(object):
    """FIFO eviction keeps the most recent 256 reversible frames."""

    def __init__(self):
        self.frames = []

    def clear(self):
        self.frames = []

    def depth(self):
        return len(self.frames)

    def push(self, board):
        """Snapshot the live board before a state-changing command."""
        if self.depth() >= HISTORY_CAP:
            dropped = self.frames.pop(0)
            if dropped is None:
                return False
        self.frames.append(clone_state(board))
        return True

    def pop(self):
        if not self.frames:
            return None
        return self.frames.pop()

    def undo(self, board):
        """Restore the most recent frame and report the rolled-back state."""
        snap = self.pop()
        if snap is None:
            return "ERR UNDO_EMPTY"
        restore_state(board, snap)
        board.undos = snap["undos"] + 1
        return "OK UNDO %d %d %d" % (board.turn, board.energy, board.score)
