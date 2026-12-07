"""Bounded undo stack that stores pre-mutation snapshots."""

from store import restore, snapshot

MAX_HISTORY = 64


class History:
    def __init__(self):
        self.snaps = []

    def clear(self):
        self.snaps = []

    def depth(self):
        return len(self.snaps)

    def record(self, game):
        self.snaps.append(snapshot(game))
        if len(self.snaps) > MAX_HISTORY:
            self.snaps.pop(0)

    def undo(self, game):
        if len(self.snaps) == 0:
            return False
        snap = self.snaps.pop()
        restore(game, snap)
        return True


def handle_undo(game, history, tokens):
    if len(tokens) != 1:
        return ["ERR ARGS"]
    if not history.undo(game):
        return ["ERR NOUNDO"]
    return [f"OK UNDO {history.depth()}"]
