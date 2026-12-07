"""Rule containers, identifier lookup and snapshot capture."""

CAPACITY = 64
MAX_HISTORY = 32


class Rule:
    __slots__ = ("rid", "name", "sev", "cat", "hits", "en")

    def __init__(self, rid, name, sev, cat, hits):
        self.rid = rid
        self.name = name
        self.sev = sev
        self.cat = cat
        self.hits = hits
        self.en = 1

    def clone(self):
        copy = Rule(self.rid, self.name, self.sev, self.cat, self.hits)
        copy.en = self.en
        return copy

    def risk(self):
        return self.sev * 10 + self.hits * 2 + self.en * 50

    def weight(self):
        return self.sev * 7 + self.hits * 3 + 20


class Store:
    def __init__(self):
        self.rules = {}
        self.history = []
        self.seq = 0

    def size(self):
        return len(self.rules)

    def get(self, rid):
        return self.rules.get(rid)

    def ids(self):
        return sorted(self.rules.keys())

    def ordered(self):
        result = []
        for rid in self.ids():
            result.append(self.rules[rid])
        return result

    def snapshot(self):
        state = {}
        for rid in self.rules:
            state[rid] = self.rules[rid].clone()
        if len(self.history) >= MAX_HISTORY:
            self.history.pop(0)
        self.history.append(state)
        self.seq += 1
        return self.seq

    def restore(self):
        if not self.history:
            return -1
        state = self.history.pop()
        self.rules = state
        return len(state)
