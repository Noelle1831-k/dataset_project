"""Arena state container, entity records and snapshot copies."""

CAPACITY = 64
UNDO_LIMIT = 128
FLAG_ZONE = 4
MAX_HP = 9999


class Fighter:
    def __init__(self, fid, team, hp, atk, armor, speed):
        self.id = fid
        self.team = team
        self.maxhp = hp
        self.hp = hp
        self.atk = atk
        self.armor = armor
        self.speed = speed
        self.zone = 1
        self.score = 0
        self.elims = 0
        self.guards = 0

    def alive(self):
        return self.hp > 0

    def copy(self):
        clone = Fighter(self.id, self.team, self.maxhp, self.atk, self.armor, self.speed)
        clone.hp = self.hp
        clone.zone = self.zone
        clone.score = self.score
        clone.elims = self.elims
        clone.guards = self.guards
        return clone


class Store:
    def __init__(self):
        self.reset()

    def reset(self):
        self.mode = "-"
        self.tick = 0
        self.budget = 0
        self.flag = 0
        self.red_caps = 0
        self.blue_caps = 0
        self.total_dmg = 0
        self.fighters = []

    def find(self, fid):
        for unit in self.fighters:
            if unit.id == fid:
                return unit
        return None

    def append(self, unit):
        if len(self.fighters) >= CAPACITY:
            return False
        self.fighters.append(unit)
        return True

    def alive_count(self, team):
        total = 0
        for unit in self.fighters:
            if unit.alive() and unit.team == team:
                total += 1
        return total

    def team_score(self, team):
        total = 0
        for unit in self.fighters:
            if unit.team == team:
                total += unit.score
        return total

    def snapshot(self):
        return {
            "mode": self.mode,
            "tick": self.tick,
            "budget": self.budget,
            "flag": self.flag,
            "red_caps": self.red_caps,
            "blue_caps": self.blue_caps,
            "total_dmg": self.total_dmg,
            "fighters": [unit.copy() for unit in self.fighters],
        }

    def restore(self, snap):
        self.mode = snap["mode"]
        self.tick = snap["tick"]
        self.budget = snap["budget"]
        self.flag = snap["flag"]
        self.red_caps = snap["red_caps"]
        self.blue_caps = snap["blue_caps"]
        self.total_dmg = snap["total_dmg"]
        self.fighters = [unit.copy() for unit in snap["fighters"]]
