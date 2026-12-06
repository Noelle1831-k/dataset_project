"""Kingdom container, terrain tables, indexing and snapshot primitives."""

TERRAINS = ("PLAIN", "FOREST", "HILL", "SWAMP", "MOUNTAIN")
MODIFIERS = {
    "PLAIN": (10000, 10000, 10000, 10000, 10000),
    "FOREST": (8000, 6000, 15000, 12000, 9000),
    "HILL": (7000, 13000, 8000, 14000, 10000),
    "SWAMP": (6000, 5000, 7000, 9000, 7000),
    "MOUNTAIN": (5000, 16000, 6000, 16000, 8000),
}

FIELDS = ("gold", "food", "wood", "army", "farms", "mines", "mills", "barracks", "prestige")

BUILD_COSTS = {"FARM": (10, 20), "MINE": (15, 30), "MILL": (20, 10), "BARRACKS": (30, 40)}
UNIT_COSTS = {"INF": (3, 2, 1, 1), "ARCH": (4, 2, 3, 2), "CAV": (6, 4, 2, 3)}


class Kingdom:
    def __init__(self, kid, name, terrain, gold, food, wood, army):
        self.id = kid
        self.name = name
        self.terrain = terrain
        self.gold = gold
        self.food = food
        self.wood = wood
        self.army = army
        self.farms = 0
        self.mines = 0
        self.mills = 0
        self.barracks = 0
        self.prestige = 0
        self.alive = True

    def mods(self):
        return MODIFIERS[self.terrain]

    def score(self):
        base = self.gold // 10 + self.food // 10 + self.wood // 10
        base += self.army + self.prestige
        base += (self.farms + self.mines + self.mills + self.barracks) * 5
        return base

    def defense(self):
        mod = self.mods()[3]
        return (self.army * mod) // 10000 + self.barracks * 8 + self.mills * 2

    def row(self):
        head = [self.name, self.terrain]
        head.extend([getattr(self, key) for key in FIELDS])
        head.append(1 if self.alive else 0)
        return tuple(head)

    def load(self, row):
        self.name = row[0]
        self.terrain = row[1]
        for index, key in enumerate(FIELDS):
            setattr(self, key, row[index + 2])
        self.alive = row[len(FIELDS) + 2] == 1


class Store:
    def __init__(self):
        self.kingdoms = {}
        self.tick = 0
        self.battles = 0
        self.conquests = 0

    def add(self, kingdom):
        self.kingdoms[kingdom.id] = kingdom

    def get(self, kid):
        return self.kingdoms.get(kid)

    def alive_ids(self):
        return [kid for kid in sorted(self.kingdoms) if self.kingdoms[kid].alive]

    def all_ids(self):
        return sorted(self.kingdoms)

    def snapshot(self):
        rows = [(kid, self.kingdoms[kid].row()) for kid in self.all_ids()]
        meta = (self.tick, self.battles, self.conquests)
        return (rows, meta)

    def restore(self, snap):
        rows, meta = snap
        self.kingdoms = {}
        for kid, row in rows:
            kingdom = Kingdom(kid, "", "PLAIN", 0, 0, 0, 0)
            kingdom.load(row)
            self.kingdoms[kid] = kingdom
        self.tick, self.battles, self.conquests = meta
