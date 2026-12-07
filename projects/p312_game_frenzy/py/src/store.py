"""Fighter container, weapon table and world initialization."""

MAX_FIGHTERS = 128
START_POINTS = 10

WEAPONS = {
    "blade": (10000, 10, 0),
    "spear": (12500, 18, 8),
    "axe": (15000, 25, 12),
    "cannon": (20000, 40, 20),
}

WEAPON_ORDER = ["blade", "spear", "axe", "cannon"]


class Fighter:
    __slots__ = ("fid", "hp", "max_hp", "atk", "defense", "energy", "score", "kills", "alive")

    def __init__(self, fid, hp, atk, defense, energy=100):
        self.fid = fid
        self.hp = hp
        self.max_hp = hp
        self.atk = atk
        self.defense = defense
        self.energy = energy
        self.score = 0
        self.kills = 0
        self.alive = True

    def copy(self):
        twin = Fighter(self.fid, self.hp, self.atk, self.defense)
        twin.max_hp = self.max_hp
        twin.energy = self.energy
        twin.score = self.score
        twin.kills = self.kills
        twin.alive = self.alive
        return twin


class World:
    def __init__(self):
        self.fighters = []
        self.points = START_POINTS
        self.unlocked = ["blade"]
        self.snapshots = []

    def clear(self):
        self.fighters = []
        self.points = START_POINTS
        self.unlocked = ["blade"]
        self.snapshots = []

    def find(self, fid):
        if not fid:
            return None
        for fighter in self.fighters:
            if fighter.fid == fid:
                return fighter
        return None

    def add(self, fighter):
        if len(self.fighters) >= MAX_FIGHTERS:
            return False
        self.fighters.append(fighter)
        return True

    def owns(self, weapon):
        return weapon in self.unlocked

    def unlock(self, weapon):
        if self.owns(weapon):
            return False
        self.unlocked.append(weapon)
        return True
