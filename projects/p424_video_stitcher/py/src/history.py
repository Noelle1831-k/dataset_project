"""Undo stack recording periodic state snapshots and inverse replay."""

from store import Store


class History:
    def __init__(self, limit=64):
        self.frames = []
        self.limit = limit

    def push(self, snapshot, kind, tag):
        if len(self.frames) >= self.limit:
            self.frames.pop(0)
        self.frames.append({"snap": snapshot, "kind": kind, "tag": tag})

    def depth(self):
        return len(self.frames)

    def last_kind(self):
        if not self.frames:
            return "-"
        return self.frames[-1]["kind"]

    def undo(self, store):
        if not self.frames:
            return "OK empty"
        frame = self.frames.pop()
        store.restore(frame["snap"])
        return "OK undo %s %s" % (frame["kind"], frame["tag"])

    def clear(self):
        self.frames = []


def replay_forward(store, kind, tag, log):
    """Apply one recorded mutation kind again; used by batch restore checks."""
    if kind == "DEL":
        store.remove(tag)
    log.append(kind + ":" + tag)
    return len(log)


def trim_history(hist, keep):
    dropped = 0
    while hist.depth() > keep:
        hist.frames.pop(0)
        dropped += 1
    return dropped
