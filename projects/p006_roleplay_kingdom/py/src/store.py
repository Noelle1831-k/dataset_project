"""Kingdom entity containers: resources, structures, army and lookup indexes."""

MAX_STRUCTURES = 256
ARMY_LIMIT = 500000
BASE_TAX_GOLD = 10
BASE_HARVEST_FOOD = 5


class Structure:
    """One constructed building with its costs and per-turn income."""

    __slots__ = ("sid", "kind", "gold_cost", "wood_cost", "stone_cost",
                 "income", "build_turn")

    def __init__(self, sid, kind, gold_cost, wood_cost, stone_cost, income, build_turn):
        self.sid = sid
        self.kind = kind
        self.gold_cost = gold_cost
        self.wood_cost = wood_cost
        self.stone_cost = stone_cost
        self.income = income
        self.build_turn = build_turn

    def total_cost(self):
        """Purchase cost summed over the three resource currencies."""
        return self.gold_cost + self.wood_cost + self.stone_cost


class State:
    """Mutable kingdom state; every field is a plain integer or a dict."""

    def __init__(self):
        self.initialized = False
        self.gold = 0
        self.food = 0
        self.wood = 0
        self.stone = 0
        self.turn = 0
        self.army = 0
        self.wins = 0
        self.territories = 0
        self.structures = {}

    def reset(self, gold, food, wood, stone):
        """Install a brand new kingdom at turn zero with an empty army."""
        self.initialized = True
        self.gold = gold
        self.food = food
        self.wood = wood
        self.stone = stone
        self.turn = 0
        self.army = 0
        self.wins = 0
        self.territories = 0
        self.structures = {}

    def count(self):
        """Number of standing structures."""
        return len(self.structures)

    def has(self, sid):
        """True when the id is already taken."""
        return sid in self.structures

    def get(self, sid):
        """Look up a structure or None."""
        return self.structures.get(sid)

    def insert(self, structure):
        """Register a freshly paid for structure."""
        self.structures[structure.sid] = structure

    def ordered_ids(self):
        """Ids sorted ascending, giving every listing a stable order."""
        return sorted(self.structures.keys())

    def at_capacity(self):
        """True when no further structure may be raised."""
        return len(self.structures) >= MAX_STRUCTURES

    def prestige(self):
        """Composite influence score of the kingdom."""
        total = self.wins * 100
        total += self.territories * 50
        total += self.count() * 10
        return total
