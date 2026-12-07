"""Bounded undo snapshots for successful planner mutations."""

HISTORY_LIMIT = 256


class History:
    def __init__(self):
        self.frames = []

    def clear(self):
        self.frames = []

    def record(self, store):
        if len(self.frames) >= HISTORY_LIMIT:
            self.frames.pop(0)
        self.frames.append(store.snapshot())

    def depth(self):
        return len(self.frames)

    def undo(self, store):
        if len(self.frames) == 0:
            return False
        snapshot = self.frames.pop()
        store.restore(snapshot)
        return True


def cmd_undo(store, history, tokens):
    if len(tokens) != 1:
        return "ERR SYNTAX"
    if not history.undo(store):
        return "ERR NO_UNDO"
    return "OK UNDO %d" % store.today
