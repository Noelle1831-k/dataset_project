"""Territory and empire containers plus deterministic map generation."""

from parser import defense_bonus

MAX_TERRITORIES = 200
MAX_EMPIRES = 64
MAX_TROOPS = 999
NEUTRAL = -1


class Territory:
    __slots__ = ("tid", "terrain", "owner", "troops", "income", "defense", "neighbors")

    def __init__(self, tid, terrain, troops, income):
        self.tid = tid
        self.terrain = terrain
        self.owner = NEUTRAL
        self.troops = troops
        self.income = income
        self.defense = defense_bonus(terrain)
        self.neighbors = []


class Empire:
    __slots__ = ("name", "gold")

    def __init__(self, name):
        self.name = name
        self.gold = 20


class Game:
    def __init__(self):
        self.ready = False
        self.count = 0
        self.tick = 0
        self.territories = []
        self.empires = []
        self.history = []

    def reset(self, count):
        self.ready = True
        self.count = count
        self.tick = 0
        self.territories = []
        self.empires = []
        for i in range(count):
            code = (i * 13 + 5) % 100
            if code < 40:
                terrain = 0
            elif code < 65:
                terrain = 1
            elif code < 82:
                terrain = 2
            elif code < 94:
                terrain = 3
            else:
                terrain = 4
            troops = 4 + (i * 11 + 7) % 23
            income = 2 + (i * 3 + 1) % 7
            terr = Territory(i + 1, terrain, troops, income)
            self.territories.append(terr)
        if count >= 2:
            for i in range(count):
                links = {(i + 1) % count, (i - 1 + count) % count, (i * 3 + 1) % count}
                links.discard(i)
                self.territories[i].neighbors = sorted(links)

    def find_empire(self, name):
        for idx in range(len(self.empires)):
            if self.empires[idx].name == name:
                return idx
        return -1

    def create_empire(self, name):
        if len(self.empires) >= MAX_EMPIRES:
            return -1
        emp = Empire(name)
        self.empires.append(emp)
        return len(self.empires) - 1

    def owned_count(self, owner):
        total = 0
        for terr in self.territories:
            if terr.owner == owner:
                total += 1
        return total

    def owned_troops(self, owner):
        total = 0
        for terr in self.territories:
            if terr.owner == owner:
                total += terr.troops
        return total

    def owned_income(self, owner):
        total = 0
        for terr in self.territories:
            if terr.owner == owner:
                total += terr.income
        return total


def adjacent(game, from_tid, to_tid):
    source = game.territories[from_tid - 1]
    for nid in source.neighbors:
        if nid == to_tid - 1:
            return True
    return False
