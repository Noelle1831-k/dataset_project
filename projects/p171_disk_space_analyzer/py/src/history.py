"""Undo stack with inverse replay over the shared store."""

from store import CAPACITY, HISTORY_LIMIT, Entry


class History:
    def __init__(self):
        self.records = []
        self.ops_total = 0

    def push(self, record):
        self.records.append(record)
        self.ops_total += 1
        if len(self.records) > HISTORY_LIMIT:
            del self.records[0]

    def depth(self):
        return len(self.records)

    def undo(self, store, count):
        applied = 0
        while applied < count and self.records:
            record = self.records.pop()
            kind = record[0]
            if kind == "ADD":
                store.remove(record[1])
                store.reclaim(record[1])
            elif kind == "UPD":
                store.set_size(record[1], record[2])
            elif kind == "DEL":
                store.restore(Entry(record[1], record[2], record[3], record[4]))
            applied += 1
        return applied


def op_undo(store, hist, count):
    if hist.depth() == 0:
        return "ERR NOTHING"
    applied = hist.undo(store, count)
    return "OK %d" % applied
