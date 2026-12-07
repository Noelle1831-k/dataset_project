"""Entity container: id keyed budget entries plus derived category index."""

from parser import MAX_HISTORY


class Entry:
    __slots__ = ("eid", "kind", "amount", "cat", "goal", "prio")

    def __init__(self, eid, kind, amount, cat, goal, prio):
        self.eid = eid
        self.kind = kind
        self.amount = amount
        self.cat = cat
        self.goal = goal
        self.prio = prio

    def clone(self):
        return Entry(self.eid, self.kind, self.amount, self.cat, self.goal, self.prio)

    def balance(self):
        if self.kind == "expense":
            return self.amount - self.goal
        return self.amount


class Store:
    def __init__(self):
        self.entries = {}
        self.history = []
        self.seq = 0

    def count(self):
        return len(self.entries)

    def find(self, eid):
        return self.entries.get(eid)

    def has(self, eid):
        return eid in self.entries

    def insert(self, entry):
        self.entries[entry.eid] = entry
        self.seq += 1

    def remove(self, eid):
        old = self.entries.get(eid)
        if old is None:
            return None
        del self.entries[eid]
        self.seq += 1
        return old

    def by_category(self, cat):
        out = []
        for eid in sorted(self.entries.keys()):
            e = self.entries[eid]
            if e.cat == cat:
                out.append(e)
        return out

    def ids_sorted(self):
        return sorted(self.entries.keys())

    def expenses(self):
        out = []
        for eid in self.ids_sorted():
            if self.entries[eid].kind == "expense":
                out.append(self.entries[eid])
        return out

    def incomes(self):
        out = []
        for eid in self.ids_sorted():
            if self.entries[eid].kind == "income":
                out.append(self.entries[eid])
        return out

    def push_history(self, record):
        self.history.append(record)
        while len(self.history) > MAX_HISTORY:
            self.history.pop(0)

    def pop_history(self):
        if len(self.history) == 0:
            return None
        return self.history.pop()
