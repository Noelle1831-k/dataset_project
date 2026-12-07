"""Indexed empire repository with aggregate counters and snapshots."""
from domain import MAX_BUILDINGS, make_building

class Registry:
    """Owns the mutable empire state used by operations and reports."""
    def __init__(self):
        self.active = False
        self.turn = 0
        self.gold = 0
        self.food = 0
        self.army = 0
        self.buildings = {}
        self.raids = 0
        self.wins = 0
        self.losses = 0
        self.alerts = 0

    def reset(self, gold, food, army):
        self.active = True
        self.turn = 0
        self.gold = gold
        self.food = food
        self.army = army
        self.buildings = {}
        self.raids = 0
        self.wins = 0
        self.losses = 0
        self.alerts = 0

    def lookup(self, build_id):
        return self.buildings.get(build_id, None)

    def add(self, build_id, kind):
        building = make_building(build_id, kind, self.turn)
        self.buildings[build_id] = building
        return building

    def ordered(self):
        return [self.buildings[key] for key in sorted(self.buildings)]

    def count(self):
        return len(self.buildings)

    def type_count(self, kind):
        return sum(1 for item in self.buildings.values() if item["type"] == kind)

    def barracks_count(self):
        return self.type_count("barracks")

    def total_levels(self):
        total = 0
        for item in self.buildings.values():
            total += item["level"]
        return total

    def snapshot(self):
        copy = []
        for item in self.ordered():
            copy.append(dict(item))
        return {"turn": self.turn, "gold": self.gold, "food": self.food,
                "army": self.army, "buildings": copy, "raids": self.raids,
                "wins": self.wins, "losses": self.losses, "alerts": self.alerts}

    def load(self, snap):
        self.active = True
        self.turn = snap["turn"]
        self.gold = snap["gold"]
        self.food = snap["food"]
        self.army = snap["army"]
        self.raids = snap["raids"]
        self.wins = snap["wins"]
        self.losses = snap["losses"]
        self.alerts = snap["alerts"]
        self.buildings = {item["id"]: dict(item) for item in snap["buildings"]}
