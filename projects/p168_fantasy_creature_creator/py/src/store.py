"""World container, creature records and indexed lookup."""


class Creature:
    """One assembled creature with cached derived metrics."""

    __slots__ = ("cid", "name", "parts", "color", "pattern", "cost",
                 "power", "agility", "charm", "total")

    def __init__(self, cid, name, parts, color, pattern):
        self.cid = cid
        self.name = name
        self.parts = parts
        self.color = color
        self.pattern = pattern
        self.cost = 0
        self.power = 0
        self.agility = 0
        self.charm = 0
        self.total = 0


class World:
    """Capacity/budget guarded dictionary of creatures plus counters."""

    def __init__(self):
        self.initialized = False
        self.capacity = 0
        self.budget = 0
        self.total_cost = 0
        self.items = {}
        self.history = []

    def reset(self, capacity, budget):
        self.initialized = True
        self.capacity = capacity
        self.budget = budget
        self.total_cost = 0
        self.items = {}
        self.history = []

    def find(self, cid):
        return self.items.get(cid)

    def count(self):
        return len(self.items)

    def free_budget(self):
        return self.budget - self.total_cost

    def is_full(self):
        return len(self.items) >= self.capacity

    def insert(self, creature):
        self.items[creature.cid] = creature
        self.total_cost += creature.cost

    def remove(self, cid):
        creature = self.items.pop(cid, None)
        if creature is not None:
            self.total_cost -= creature.cost
        return creature

    def ordered_ids(self):
        """Deterministic ascending identifier order for listings."""
        return sorted(self.items.keys())

    def all_creatures(self):
        return [self.items[cid] for cid in self.ordered_ids()]

    def sum_of(self, metric):
        total = 0
        for cid in self.items:
            total += getattr(self.items[cid], metric)
        return total
