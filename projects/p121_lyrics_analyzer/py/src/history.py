"""Undo stack storing complete corpus snapshots."""

from parser import MAX_HIST


class History:
    """Bounded stack of pre-mutation corpus snapshots."""

    def __init__(self):
        self.snaps = []

    def depth(self):
        return len(self.snaps)

    def push(self, store):
        if len(self.snaps) >= MAX_HIST:
            self.snaps.pop(0)
        snap = store.snapshot()
        self.snaps.append(snap)
        return len(self.snaps)

    def drop(self):
        if len(self.snaps) > 0:
            self.snaps.pop()
        return len(self.snaps)

    def undo(self, store, steps):
        """Revert `steps` mutations; returns remaining depth or -1 on failure."""
        if steps < 1 or steps > len(self.snaps):
            return -1
        index = len(self.snaps) - steps
        saved = self.snaps[index]
        while len(self.snaps) > index:
            self.snaps.pop()
        store.restore(saved)
        return len(self.snaps)


def do_undo(store, history, args):
    if len(args) == 0:
        steps = 1
    elif len(args) == 1:
        steps = None
        text = args[0]
        if text.isdigit():
            steps = int(text)
        if steps is None or steps < 1 or steps > MAX_HIST:
            return ["ERR NUM"]
    else:
        return ["ERR ARGS"]
    left = history.undo(store, steps)
    if left < 0:
        return ["ERR UNDO"]
    return ["OK UNDO %d %d" % (steps, left)]
