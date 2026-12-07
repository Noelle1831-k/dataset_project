"""Kingdom containers, lookup indexes and shared economy tables."""

from parser import TYPES

COST = {
    "castle": (40, 0, 30),
    "farm": (10, 0, 5),
    "market": (20, 0, 10),
    "mine": (25, 5, 0),
    "barracks": (15, 10, 5),
}

YIELD = {
    "castle": (0, 0, 0, 6, 4, 0),
    "farm": (0, 8, 0, 0, 0, 0),
    "market": (7, 0, 0, 0, 0, 0),
    "mine": (0, 0, 6, 0, 0, 0),
    "barracks": (0, 0, 0, 0, 0, 3),
}

MAX_LEVEL = 5
MAX_BUILDINGS = 64


class Building:
    """One owned structure with its accumulated investment."""

    __slots__ = ("name", "kind", "level", "inv_gold", "inv_food", "inv_stone")

    def __init__(self, name, kind, level, inv_gold, inv_food, inv_stone):
        self.name = name
        self.kind = kind
        self.level = level
        self.inv_gold = inv_gold
        self.inv_food = inv_food
        self.inv_stone = inv_stone

    def invested(self):
        return (self.inv_gold, self.inv_food, self.inv_stone)


class Kingdom:
    """All mutable game state, including the bounded undo stack."""

    def __init__(self, gold, food, stone):
        self.gold = gold
        self.food = food
        self.stone = stone
        self.prestige = 0
        self.defense = 0
        self.army = 0
        self.tick = 0
        self.buildings = []
        self.history = []

    def find(self, name):
        index = 0
        while index < len(self.buildings):
            if self.buildings[index].name == name:
                return index
            index += 1
        return -1

    def add(self, building):
        if len(self.buildings) >= MAX_BUILDINGS:
            return False
        self.buildings.append(building)
        return True

    def remove_at(self, index):
        return self.buildings.pop(index)

    def level_total(self):
        total = 0
        for building in self.buildings:
            total += building.level
        return total

    def count_kind(self, kind):
        count = 0
        for building in self.buildings:
            if building.kind == kind:
                count += 1
        return count

    def by_kind(self, kind):
        return [b for b in self.buildings if b.kind == kind]


def kind_order(kind):
    index = 0
    while index < len(TYPES):
        if TYPES[index] == kind:
            return index
        index += 1
    return len(TYPES)
