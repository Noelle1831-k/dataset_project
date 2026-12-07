"""Snapshot undo history with a bounded frame window."""
from store import Store

HISTORY_MAX = 64


class History:
    """Stores pre-mutation roster snapshots in arrival order."""

    def __init__(self):
        self.frames = []

    def reset(self):
        self.frames = []

    def depth(self):
        return len(self.frames)

    def record(self, store):
        self.frames.append(store.snapshot())
        while len(self.frames) > HISTORY_MAX:
            self.frames.pop(0)

    def undo(self, store, steps):
        restored = 0
        while restored < steps:
            if not self.frames:
                break
            snap = self.frames.pop()
            store.restore(snap)
            restored += 1
        return restored


def undo_command(store, history, args):
    """Handle UNDO [n]; defaults to a single rollback step."""
    steps = 1
    if len(args) > 1:
        return ["ERR ARGS"]
    if len(args) == 1:
        ok, value = _parse_steps(args[0])
        if not ok:
            return ["ERR ARGS"]
        steps = value
    restored = history.undo(store, steps)
    return ["OK UNDO %d %d" % (restored, store.count())]


def _parse_steps(token):
    if not token:
        return False, 0
    value = 0
    for ch in token:
        if ch < "0" or ch > "9":
            return False, 0
        value = value * 10 + (ord(ch) - 48)
        if value > 1000:
            return False, 0
    if value < 1:
        return False, 0
    return True, value
