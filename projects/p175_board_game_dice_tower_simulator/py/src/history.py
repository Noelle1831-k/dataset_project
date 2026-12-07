"""Undo stack: bounded snapshot history with inverse replay support."""

import store

MAX_DEPTH = 256


class History:
    """Holds game snapshots taken right before each mutating command."""

    def __init__(self):
        self.frames = []

    def push(self, game):
        """Record the pre-mutation state, trimming the oldest frame."""
        frame = game.snapshot()
        self.frames.append(frame)
        if len(self.frames) > MAX_DEPTH:
            self.frames.pop(0)
        return len(self.frames)

    def pop(self):
        if not self.frames:
            return None
        return self.frames.pop()

    def clear(self):
        self.frames = []

    def depth(self):
        return len(self.frames)

    def undo(self, game):
        """Restore the last snapshot; return the remaining depth or -1."""
        frame = self.pop()
        if frame is None:
            return -1
        game.restore(frame)
        return len(self.frames)

    def peek_roll_count(self):
        """Inspect the newest frame without consuming it."""
        if not self.frames:
            return 0
        return len(self.frames[-1].rolls)


def undo_command(game, hist):
    """Apply one UNDO step and format the protocol line."""
    remaining = hist.undo(game)
    if remaining < 0:
        return None, "ERR EMPTY"
    return game, "OK UNDO %d" % remaining


def replay_depth(hist):
    """Total number of restorable frames, used by STATE."""
    return hist.depth()


def tier_history(frames):
    """Collect tier counts across snapshots for diagnostic reports."""
    counts = []
    for frame in frames:
        counts.append(len(frame.tiers))
    return counts
