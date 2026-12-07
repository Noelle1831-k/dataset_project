"""Entity records plus the in-memory ledger that indexes them."""

MAX_ITEMS = 1024
MAX_LIMITS = 64


class Entity:
    """One income or expense row."""

    def __init__(self, eid, kind, cat, amount, day):
        self.eid = eid
        self.kind = kind
        self.cat = cat
        self.amount = amount
        self.day = day

    def clone(self):
        return Entity(self.eid, self.kind, self.cat, self.amount, self.day)

    def line(self):
        return "%s %s %s %d %d" % (self.eid, self.kind, self.cat, self.amount, self.day)


class Store:
    """Dict backed ledger with a bounded action history."""

    def __init__(self):
        self.items = {}
        self.limits = {}
        self.history = []

    def find(self, eid):
        return self.items.get(eid)

    def count(self):
        return len(self.items)

    def can_add(self):
        return len(self.items) < MAX_ITEMS

    def insert(self, ent):
        if len(self.items) >= MAX_ITEMS:
            return False
        self.items[ent.eid] = ent
        return True

    def remove(self, eid):
        if eid not in self.items:
            return None
        return self.items.pop(eid)

    def limit_of(self, cat):
        return self.limits.get(cat, 0)

    def set_limit(self, cat, cents):
        if cents == 0:
            self.limits.pop(cat, None)
        else:
            if len(self.limits) >= MAX_LIMITS and cat not in self.limits:
                return False
            self.limits[cat] = cents
        return True

    def categories(self):
        names = []
        for ent in self.items.values():
            if ent.kind == "exp" and ent.cat not in names:
                names.append(ent.cat)
        names.sort()
        return names
