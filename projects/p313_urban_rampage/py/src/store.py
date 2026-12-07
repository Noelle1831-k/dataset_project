"""Core entity container, capacity rules and world initialization."""

MAX_HEAT = 10000
MAX_CREW = 999
MAX_CRIMES = 1000000
MAX_LEVEL = 9


class District(object):
    """One city district tracked by the simulation."""

    __slots__ = ("did", "name", "heat", "crew", "crimes", "level")

    def __init__(self, did, name, heat, crew, crimes, level):
        self.did = did
        self.name = name
        self.heat = heat
        self.crew = crew
        self.crimes = crimes
        self.level = level

    def snapshot(self):
        return (self.did, self.name, self.heat, self.crew, self.crimes, self.level)

    def restore(self, snap):
        self.did = snap[0]
        self.name = snap[1]
        self.heat = snap[2]
        self.crew = snap[3]
        self.crimes = snap[4]
        self.level = snap[5]


class World(object):
    """Whole simulated city: district table, capacity, history depth and clock."""

    def __init__(self):
        self.reset(0, 0, 0)

    def reset(self, seed, capacity, heat_limit):
        self.seed = seed
        self.capacity = capacity
        self.heat_limit = heat_limit
        self.districts = {}
        self.has_init = True
        self.tick = 0
        self.history_depth = 0

    def clear(self):
        self.seed = 0
        self.capacity = 0
        self.heat_limit = 0
        self.districts = {}
        self.has_init = False
        self.tick = 0
        self.history_depth = 0

    def size(self):
        return len(self.districts)

    def find(self, did):
        if did in self.districts:
            return self.districts[did]
        return None

    def find_by_name(self, name):
        keys = sorted(self.districts.keys())
        for key in keys:
            node = self.districts[key]
            if node.name == name:
                return node
        return None

    def add(self, node):
        if self.size() >= self.capacity:
            return False
        self.districts[node.did] = node
        return True

    def ordered(self):
        return [self.districts[key] for key in sorted(self.districts.keys())]
