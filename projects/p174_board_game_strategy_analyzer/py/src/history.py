"""Undo stack with inverse-state replay over the strategy store."""
from store import Strategy

HISTORY_LIMIT = 256


class History:
    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def push(self, kind, snapshot):
        record = {"kind": kind, "snap": snapshot}
        self.entries.append(record)
        while len(self.entries) > HISTORY_LIMIT:
            self.entries.pop(0)

    def _revert(self, record, store):
        kind = record["kind"]
        snap = record["snap"]
        if kind == "A":
            store.remove(snap["sid"])
            return
        strat = store.get(snap["sid"])
        if strat is None:
            strat = Strategy(snap["sid"], snap["name"], snap["lane"], snap["power"])
        strat.restore(snap)
        store.insert(strat)

    def undo(self, steps, store):
        applied = 0
        while applied < steps and len(self.entries) > 0:
            record = self.entries.pop()
            self._revert(record, store)
            applied += 1
        return applied
