"""Core kingdom container, static conquest targets and snapshot support."""

BUILD_TYPES = ("farm", "mine", "barracks", "wall")
UNIT_TYPES = ("infantry", "archer", "cavalry")
BUILD_COST = {"farm": (30, 20), "mine": (20, 30), "barracks": (50, 50), "wall": (25, 40)}
UNIT_COST = {"infantry": (10, 5), "archer": (15, 8), "cavalry": (25, 12)}
UNIT_POWER = {"infantry": 3, "archer": 4, "cavalry": 7}
MAX_HISTORY = 64

TARGET_TABLE = (
    (1, "Rivermoor", 18, 120, 60),
    (2, "Stonehold", 34, 260, 110),
    (3, "Emberfield", 52, 410, 170),
    (4, "Northwatch", 70, 540, 230),
    (5, "GildedPass", 96, 720, 300),
    (6, "Ironvale", 128, 940, 380),
    (7, "Crownspire", 184, 1400, 520),
    (8, "SunkenReach", 58, 470, 190),
)


class Kingdom:
    def __init__(self):
        self.gold = 0
        self.food = 0
        self.wood = 0
        self.tick = 0
        self.buildings = {}
        self.army = {}
        self.targets = []
        self.history = []
        self.initialized = False
        self.clear()

    def clear(self):
        self.buildings = {"farm": 0, "mine": 0, "barracks": 0, "wall": 0}
        self.army = {"infantry": 0, "archer": 0, "cavalry": 0}
        self.history = []
        self.targets = []
        for row in TARGET_TABLE:
            self.targets.append({
                "id": row[0],
                "name": row[1],
                "defense": row[2],
                "loot": row[3],
                "food": row[4],
                "conquered": False,
            })

    def reset(self, gold, food, wood):
        self.gold = gold
        self.food = food
        self.wood = wood
        self.tick = 0
        self.clear()
        self.initialized = True

    def army_total(self):
        total = 0
        for unit in UNIT_TYPES:
            total += self.army[unit]
        return total

    def army_cap(self):
        return 20 + 12 * self.buildings["barracks"]

    def combat_power(self):
        power = 0
        for unit in UNIT_TYPES:
            power += UNIT_POWER[unit] * self.army[unit]
        return power

    def wall_defense(self):
        return 2 * self.buildings["wall"]

    def building_total(self):
        total = 0
        for kind in BUILD_TYPES:
            total += self.buildings[kind]
        return total

    def conquered_total(self):
        total = 0
        for target in self.targets:
            if target["conquered"]:
                total += 1
        return total

    def find_target(self, target_id):
        for target in self.targets:
            if target["id"] == target_id:
                return target
        return None

    def snapshot(self):
        copy = {}
        copy["gold"] = self.gold
        copy["food"] = self.food
        copy["wood"] = self.wood
        copy["tick"] = self.tick
        copy["buildings"] = dict(self.buildings)
        copy["army"] = dict(self.army)
        copy["targets"] = [dict(target) for target in self.targets]
        return copy

    def restore(self, snapshot):
        self.gold = snapshot["gold"]
        self.food = snapshot["food"]
        self.wood = snapshot["wood"]
        self.tick = snapshot["tick"]
        self.buildings = dict(snapshot["buildings"])
        self.army = dict(snapshot["army"])
        self.targets = [dict(target) for target in snapshot["targets"]]
