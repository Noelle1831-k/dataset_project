"""Core entity containers, indexing, capacity and state initialisation."""

MAX_ITEMS = 1024
MAX_GOALS = 64
MAX_HISTORY = 1000


class Entry:
    __slots__ = ("eid", "kind", "cat", "cents", "day")

    def __init__(self, eid, kind, cat, cents, day):
        self.eid = eid
        self.kind = kind
        self.cat = cat
        self.cents = cents
        self.day = day

    def copy(self):
        return Entry(self.eid, self.kind, self.cat, self.cents, self.day)


class Store:
    def __init__(self):
        self.items = []
        self.goals = {}
        self.hist = []
        self.index = {}

    def find(self, eid):
        pos = self.index.get(eid)
        if pos is None:
            return None
        return self.items[pos]

    def add(self, entry):
        if len(self.items) >= MAX_ITEMS:
            return False
        self.index[entry.eid] = len(self.items)
        self.items.append(entry)
        return True

    def remove(self, eid):
        pos = self.index.get(eid)
        if pos is None:
            return None
        removed = self.items.pop(pos)
        del self.index[eid]
        cursor = pos
        while cursor < len(self.items):
            self.index[self.items[cursor].eid] = cursor
            cursor += 1
        return removed

    def goal_limit(self, cat):
        return self.goals.get(cat)

    def set_goal(self, cat, limit):
        if cat not in self.goals and len(self.goals) >= MAX_GOALS:
            return False
        self.goals[cat] = limit
        return True

    def remove_goal(self, cat):
        if cat in self.goals:
            del self.goals[cat]

    def expense_amounts(self):
        return [e.cents for e in self.items if e.kind == "E"]

    def spending_by_category(self):
        totals = {}
        for entry in self.items:
            if entry.kind == "E":
                totals[entry.cat] = totals.get(entry.cat, 0) + entry.cents
        return totals
