"""LIFO undo stack holding inverse operations for replay."""

from parser import HISTORY_CAP
from store import Record

KIND_DELETE = 1
KIND_UPDATE = 2
KIND_ADD = 3


class History:
    def __init__(self):
        self.ops = []

    def reset(self):
        self.ops = []

    def size(self):
        return len(self.ops)

    def push_delete(self, rid):
        self._push((KIND_DELETE, rid, "", "", 0, 0))

    def push_update(self, rid, score, frames):
        self._push((KIND_UPDATE, rid, "", "", score, frames))

    def push_add(self, rec):
        self._push((KIND_ADD, rec.id, rec.athlete, rec.sport, rec.score, rec.frames))

    def _push(self, op):
        if len(self.ops) >= HISTORY_CAP:
            self.ops.pop(0)
        self.ops.append(op)

    def undo(self, store):
        if not self.ops:
            return "ERR EMPTY_HISTORY"
        op = self.ops.pop()
        kind = op[0]
        rid = op[1]
        if kind == KIND_DELETE:
            store.remove(rid)
        elif kind == KIND_UPDATE:
            rec = store.get(rid)
            if rec is not None:
                rec.score = op[4]
                rec.frames = op[5]
        else:
            store.insert(Record(op[1], op[2], op[3], op[4], op[5]))
        return "OK UNDO %d" % rid
