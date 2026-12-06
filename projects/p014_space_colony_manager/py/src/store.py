MAX_STRUCTURES = 12
MAX_LEVEL = 5
MAX_HISTORY = 64


class Structure:
    __slots__ = ("ident", "kind", "level")

    def __init__(self, ident, kind, level=1):
        self.ident = ident
        self.kind = kind
        self.level = level


class Colony:
    __slots__ = (
        "planet", "turn", "credits", "alloys", "energy", "science",
        "food", "pop", "next_id", "structures",
    )

    def __init__(self, planet, credits, alloys):
        self.planet = planet
        self.turn = 0
        self.credits = credits
        self.alloys = alloys
        self.energy = 30
        self.science = 0
        self.food = 20
        self.pop = 4
        self.next_id = 1
        self.structures = []

    def clone(self):
        copy = Colony(self.planet, self.credits, self.alloys)
        copy.turn = self.turn
        copy.energy = self.energy
        copy.science = self.science
        copy.food = self.food
        copy.pop = self.pop
        copy.next_id = self.next_id
        copy.structures = [
            Structure(item.ident, item.kind, item.level)
            for item in self.structures
        ]
        return copy

    def capacity(self):
        cap = 4
        for item in self.structures:
            if item.kind == "HAB":
                cap += item.level * 4
        return cap

    def total_levels(self):
        total = 0
        for item in self.structures:
            total += item.level
        return total


def lookup(colony, ident):
    for item in colony.structures:
        if item.ident == ident:
            return item
    return None


def kind_count(colony, kind):
    count = 0
    for item in colony.structures:
        if item.kind == kind:
            count += 1
    return count
