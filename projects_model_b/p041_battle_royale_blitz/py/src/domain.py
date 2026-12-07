"""Battle-royale domain objects, constants, and invariant checks."""
import re

ID_RE = re.compile(r"^[a-z0-9_]{2,12}$")
WEAPONS = {"pistol": (20, 18), "smg": (30, 14), "rifle": (60, 26), "sniper": (100, 40)}
TEAMS = ("alpha", "beta", "solo")
STATUSES = ("alive", "dead", "all")


class DomainError(Exception):
    """Domain rule violation with a stable code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Player:
    """One registered combatant."""

    def __init__(self, pid, team, weapon, hp, armor, x, y, kits, kills=0, deaths=0):
        self.id = pid
        self.team = team
        self.weapon = weapon
        self.hp = hp
        self.armor = armor
        self.x = x
        self.y = y
        self.kits = kits
        self.kills = kills
        self.deaths = deaths

    def status(self):
        return "alive" if self.hp > 0 else "dead"

    def in_zone(self, radius):
        return self.x * self.x + self.y * self.y <= radius * radius

    def score(self, radius):
        bonus = 40 if self.in_zone(radius) else 0
        return self.kills * 100 + self.hp * 2 + self.armor * 3 + self.kits * 5 + bonus

    def distance_to(self, other):
        return abs(self.x - other.x) + abs(self.y - other.y)

    def snapshot(self):
        return {"id": self.id, "team": self.team, "weapon": self.weapon,
                "hp": self.hp, "armor": self.armor, "x": self.x, "y": self.y,
                "kits": self.kits, "kills": self.kills, "deaths": self.deaths}

    @classmethod
    def restore(cls, data):
        return cls(data["id"], data["team"], data["weapon"], data["hp"],
                   data["armor"], data["x"], data["y"], data["kits"],
                   data["kills"], data["deaths"])


def build_player(args, size, decode_int, decode_text):
    """Validate a REGISTER argument map and return a Player."""
    pid = decode_text(args, "id", required=True)
    if not ID_RE.match(pid):
        raise DomainError("ARG")
    hp = decode_int(args, "hp", 100)
    armor = decode_int(args, "armor", 0)
    kits = decode_int(args, "kits", 1)
    x = decode_int(args, "x", 0)
    y = decode_int(args, "y", 0)
    weapon = decode_text(args, "weapon", "pistol")
    team = decode_text(args, "team", "solo")
    if not 1 <= hp <= 150 or not 0 <= armor <= 100:
        raise DomainError("ARG")
    if not 0 <= kits <= 10 or abs(x) > size or abs(y) > size:
        raise DomainError("ARG")
    if weapon not in WEAPONS or team not in TEAMS:
        raise DomainError("ARG")
    return Player(pid, team, weapon, hp, armor, x, y, kits)
