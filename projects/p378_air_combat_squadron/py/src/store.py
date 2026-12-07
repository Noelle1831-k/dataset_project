"""Squadron entity container, index and snapshot support."""

MAX_CREDITS = 1000000
MAX_FUEL = 1000000
MAX_STAT = 200


class Plane:
    def __init__(self, pid, cls, atk, defense, speed, cost):
        self.pid = pid
        self.cls = cls
        self.atk = atk
        self.defense = defense
        self.speed = speed
        self.cost = cost
        self.missions = 0
        self.kills = 0
        self.damage = 0

    def power(self):
        return self.atk * 3 + self.defense * 2 + self.speed

    def field_value(self, name):
        if name == "atk":
            return self.atk
        if name == "def":
            return self.defense
        if name == "speed":
            return self.speed
        if name == "power":
            return self.power()
        if name == "missions":
            return self.missions
        if name == "kills":
            return self.kills
        return self.damage

    def set_field(self, name, value):
        if name == "atk":
            self.atk = value
        elif name == "def":
            self.defense = value
        else:
            self.speed = value

    def copy(self):
        clone = Plane(self.pid, self.cls, self.atk, self.defense, self.speed, self.cost)
        clone.missions = self.missions
        clone.kills = self.kills
        clone.damage = self.damage
        return clone


class Squadron:
    def __init__(self):
        self.reset("none", 0, 0)

    def reset(self, name, credits, fuel):
        self.name = name
        self.credits = credits
        self.fuel = fuel
        self.turn = 0
        self.active = True
        self.planes = []
        self.index = {}

    def find(self, pid):
        if pid in self.index:
            return self.index[pid]
        return None

    def insert(self, plane):
        self.planes.append(plane)
        self.index[plane.pid] = plane

    def count(self):
        return len(self.planes)

    def total_power(self):
        total = 0
        for plane in self.planes:
            total += plane.power()
        return total

    def sorted_ids(self):
        ids = []
        for plane in self.planes:
            ids.append(plane.pid)
        ids.sort()
        return ids

    def snapshot(self):
        planes = []
        for plane in self.planes:
            planes.append(plane.copy())
        return {
            "name": self.name,
            "credits": self.credits,
            "fuel": self.fuel,
            "turn": self.turn,
            "planes": planes,
        }

    def restore(self, snap):
        self.name = snap["name"]
        self.credits = snap["credits"]
        self.fuel = snap["fuel"]
        self.turn = snap["turn"]
        self.active = True
        self.planes = []
        self.index = {}
        for plane in snap["planes"]:
            self.insert(plane.copy())
