"""Class record container and deterministic ID ordering."""

from parser import ROLES


class ClassRec:
    __slots__ = ("id", "role", "power", "cost", "synergy")

    def __init__(self, ident, role, power, cost, synergy):
        self.id = ident
        self.role = role
        self.power = power
        self.cost = cost
        self.synergy = synergy

    def copy(self):
        return ClassRec(self.id, self.role, self.power, self.cost, self.synergy)


class Store:
    def __init__(self):
        self.items = {}

    def get(self, ident):
        return self.items.get(ident)

    def put(self, rec):
        self.items[rec.id] = rec

    def remove(self, ident):
        if ident in self.items:
            del self.items[ident]

    def ordered(self):
        return [self.items[key] for key in sorted(self.items)]

    def count(self):
        return len(self.items)


def role_counts(items):
    counts = {role: 0 for role in ROLES}
    for rec in items:
        counts[rec.role] += 1
    return counts
