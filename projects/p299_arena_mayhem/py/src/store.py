"""Arena world state, fighter roster and snapshot/restore primitives."""

MAX_FIGHTERS = 128
MAX_HP = 100
MAX_ARMOR = 50
START_HP = 100

WEAPONS = {
    "PISTOL": (2, 10),
    "RIFLE": (3, 20),
    "SHOTGUN": (1, 35),
    "SNIPER": (6, 40),
}


def weapon_range(name):
    spec = WEAPONS.get(name)
    return spec[0] if spec is not None else 0


def weapon_damage(name):
    spec = WEAPONS.get(name)
    return spec[1] if spec is not None else 0


def manhattan(x1, y1, x2, y2):
    dx = x1 - x2
    dy = y1 - y2
    if dx < 0:
        dx = -dx
    if dy < 0:
        dy = -dy
    return dx + dy


class Arena:
    def __init__(self):
        self.ready = False
        self.width = 0
        self.height = 0
        self.tick = 0
        self.moves = 0
        self.attacks = 0
        self.pickups = 0
        self.damage = 0
        self.kills = 0
        self.fighters = []

    def reset(self, width, height):
        self.ready = True
        self.width = width
        self.height = height
        self.tick = 0
        self.moves = 0
        self.attacks = 0
        self.pickups = 0
        self.damage = 0
        self.kills = 0
        self.fighters = []

    def find(self, fid):
        for f in self.fighters:
            if f["id"] == fid:
                return f
        return None

    def alive_count(self):
        count = 0
        for f in self.fighters:
            if f["alive"]:
                count += 1
        return count

    def sum_hp(self):
        total = 0
        for f in self.fighters:
            if f["alive"]:
                total += f["hp"]
        return total

    def sum_armor(self):
        total = 0
        for f in self.fighters:
            if f["alive"]:
                total += f["armor"]
        return total

    def living(self):
        out = []
        for f in self.fighters:
            if f["alive"]:
                out.append(f)
        return out

    def add(self, fid, x, y):
        fighter = {
            "id": fid,
            "x": x,
            "y": y,
            "hp": START_HP,
            "armor": 0,
            "weapon": "PISTOL",
            "alive": True,
            "kills": 0,
        }
        self.fighters.append(fighter)
        return fighter

    def snapshot(self):
        return {
            "width": self.width,
            "height": self.height,
            "tick": self.tick,
            "moves": self.moves,
            "attacks": self.attacks,
            "pickups": self.pickups,
            "damage": self.damage,
            "kills": self.kills,
            "fighters": [dict(f) for f in self.fighters],
        }

    def restore(self, snap):
        self.width = snap["width"]
        self.height = snap["height"]
        self.tick = snap["tick"]
        self.moves = snap["moves"]
        self.attacks = snap["attacks"]
        self.pickups = snap["pickups"]
        self.damage = snap["damage"]
        self.kills = snap["kills"]
        self.fighters = [dict(f) for f in snap["fighters"]]
