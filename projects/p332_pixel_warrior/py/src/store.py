"""Mutable arena state, entity container and snapshot support."""

TYPES = ("grunt", "brute", "elite")
TYPE_BASE = {"grunt": 10, "brute": 25, "elite": 40}
WEAPONS = ("blade", "axe", "bow")
MAX_ENEMIES = 200
MAX_LEVEL = 5
START_ATK = 5
START_COINS = 200


class Enemy:
    """One pixel monster living in the arena."""

    __slots__ = ("eid", "etype", "hp", "max_hp", "atk", "wave")

    def __init__(self, eid, etype, hp, atk, wave):
        self.eid = eid
        self.etype = etype
        self.hp = hp
        self.max_hp = hp
        self.atk = atk
        self.wave = wave


class Game:
    """Whole simulation state, cheap to copy for snapshot based undo."""

    def __init__(self):
        self.started = False
        self.wave = 0
        self.max_waves = 0
        self.hp = 0
        self.max_hp = 0
        self.atk = START_ATK
        self.score = 0
        self.coins = 0
        self.enemies = []
        self.weapons = {"blade": 0, "axe": 0, "bow": 0}

    def reset(self, max_waves, hp):
        self.started = True
        self.wave = 1
        self.max_waves = max_waves
        self.hp = hp
        self.max_hp = hp
        self.atk = START_ATK
        self.score = 0
        self.coins = START_COINS
        self.enemies = []
        self.weapons = {"blade": 0, "axe": 0, "bow": 0}

    def mode(self):
        if not self.started:
            return "idle"
        if self.hp <= 0:
            return "dead"
        return "active"

    def find_index(self, eid):
        index = 0
        while index < len(self.enemies):
            if self.enemies[index].eid == eid:
                return index
            index += 1
        return -1

    def get(self, eid):
        index = self.find_index(eid)
        if index < 0:
            return None
        return self.enemies[index]

    def add(self, enemy):
        if len(self.enemies) >= MAX_ENEMIES:
            return False
        self.enemies.append(enemy)
        return True

    def remove_at(self, index):
        if index < 0 or index >= len(self.enemies):
            return False
        del self.enemies[index]
        return True

    def snapshot(self):
        """Return a fully detached copy of the mutable state."""
        copied = []
        for enemy in self.enemies:
            copied.append(
                {
                    "eid": enemy.eid,
                    "etype": enemy.etype,
                    "hp": enemy.hp,
                    "max_hp": enemy.max_hp,
                    "atk": enemy.atk,
                    "wave": enemy.wave,
                }
            )
        return {
            "wave": self.wave,
            "hp": self.hp,
            "atk": self.atk,
            "score": self.score,
            "coins": self.coins,
            "enemies": copied,
            "weapons": dict(self.weapons),
        }

    def restore(self, snap):
        """Rebuild living entities from a snapshot dictionary."""
        self.wave = snap["wave"]
        self.hp = snap["hp"]
        self.atk = snap["atk"]
        self.score = snap["score"]
        self.coins = snap["coins"]
        self.weapons = dict(snap["weapons"])
        rebuilt = []
        for row in snap["enemies"]:
            unit = Enemy(row["eid"], row["etype"], 1, row["atk"], row["wave"])
            unit.hp = row["hp"]
            unit.max_hp = row["max_hp"]
            rebuilt.append(unit)
        self.enemies = rebuilt
