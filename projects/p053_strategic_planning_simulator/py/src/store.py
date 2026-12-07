"""Core entity store, indexing helpers and world initialization."""


class Unit:
    def __init__(self, uid, name, kind, power, cost):
        self.uid = uid
        self.name = name
        self.kind = kind
        self.power = power
        self.cost = cost
        self.status = "ACTIVE"

    def clone(self):
        copy = Unit(self.uid, self.name, self.kind, self.power, self.cost)
        copy.status = self.status
        return copy

    def is_live(self):
        return self.status != "RETIRED"


def make_unit(uid, name, kind, power, cost):
    return Unit(uid, name, kind, power, cost)


class Store:
    def __init__(self):
        self.tick = 0
        self.budget = 0
        self.units = {}

    def reset(self, budget):
        self.tick = 0
        self.budget = budget
        self.units = {}

    def add(self, unit):
        self.units[unit.uid] = unit

    def get(self, uid):
        return self.units.get(uid)

    def has(self, uid):
        return uid in self.units

    def remove(self, uid):
        if uid in self.units:
            del self.units[uid]
            return True
        return False

    def ids(self):
        return sorted(self.units.keys())

    def live_ids(self):
        out = []
        for uid in self.ids():
            if self.units[uid].is_live():
                out.append(uid)
        return out

    def count_status(self, status):
        total = 0
        for uid in self.units:
            if self.units[uid].status == status:
                total += 1
        return total

    def snapshot(self):
        payload = {}
        for uid in self.units:
            payload[uid] = self.units[uid].clone()
        return (self.tick, self.budget, payload)

    def restore(self, snap):
        self.tick = snap[0]
        self.budget = snap[1]
        self.units = {}
        for uid in snap[2]:
            self.units[uid] = snap[2][uid].clone()
