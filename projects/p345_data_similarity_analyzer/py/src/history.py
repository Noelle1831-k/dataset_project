"""Bounded undo stack recording inverse snapshots of mutating commands."""

from parser import MAX_HISTORY
from mutations import replace_from_history


class UndoRecord:
    def __init__(self, kind, ds_id, existed, tokens):
        self.kind = kind
        self.ds_id = ds_id
        self.existed = existed
        self.tokens = tokens


class History:
    def __init__(self):
        self.records = []

    def record(self, kind, ds_id, existed, tokens):
        self.records.append(UndoRecord(kind, ds_id, existed, list(tokens)))
        if len(self.records) > MAX_HISTORY:
            del self.records[0]

    def size(self):
        return len(self.records)

    def undo(self, store):
        if len(self.records) == 0:
            return ["ERR NOTHING"]
        record = self.records.pop()
        restored = replace_from_history(store, record.ds_id, record.existed, record.tokens)
        if not restored:
            return ["ERR CAP"]
        return ["UNDO %s" % record.kind]
