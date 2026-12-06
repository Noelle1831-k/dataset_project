"""Core territory container, lookup and snapshot primitives."""

import parser

MAX_ITEMS = 32
MAX_HISTORY = 64


class Territory:
    __slots__ = ("tid", "name", "terrain", "power", "loyalty")

    def __init__(self, tid, name, terrain, power, loyalty):
        self.tid = tid
        self.name = name
        self.terrain = terrain
        self.power = power
        self.loyalty = loyalty


class Store:
    def __init__(self, gold=0, food=0):
        self.gold = gold
        self.food = food
        self.items = []
        self.history = []

    def find(self, tid):
        for item in self.items:
            if item.tid == tid:
                return item
        return None

    def add(self, territory):
        self.items.append(territory)

    def remove(self, tid):
        for index, item in enumerate(self.items):
            if item.tid == tid:
                del self.items[index]
                return item
        return None

    def count(self):
        return len(self.items)

    def snapshot(self):
        rows = []
        for item in self.items:
            rows.append((item.tid, item.name, item.terrain, item.power, item.loyalty))
        return (self.gold, self.food, rows)

    def restore(self, snapshot):
        self.gold, self.food, rows = snapshot
        self.items = []
        for tid, name, terrain, power, loyalty in rows:
            self.add(Territory(tid, name, terrain, power, loyalty))

    def territory_score(self, item):
        return parser.territory_score(item.power, item.loyalty, item.terrain)
