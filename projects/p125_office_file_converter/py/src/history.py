"""Undo stack: records inverse snapshots and replays them on UNDO."""

from parser import Err


class History:
    def __init__(self):
        self.stack = []

    def push(self, record):
        self.stack.append(record)
        return record

    def depth(self):
        return len(self.stack)

    def pop(self):
        if not self.stack:
            raise Err("EMPTY")
        return self.stack.pop()


def undo(store, hist):
    record = hist.pop()
    cmd = record["cmd"]
    jid = record["id"]
    snap = record["snap"]
    store.restore(jid, snap)
    return "OK UNDO %s %s" % (cmd, jid)
