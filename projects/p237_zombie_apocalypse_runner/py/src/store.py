"""Character tables, survivor entities and the mutable world container."""

from parser import ParseError

CHARS = {
    "RUNNER": (80, 120, 6, 2),
    "SNIPER": (70, 90, 12, 1),
    "TANK": (140, 70, 5, 5),
    "SCOUT": (60, 110, 7, 3),
}
ZONE_COUNT = 24
MAX_SURVIVORS = 64
SNAP_LIMIT = 32


class Survivor:
    """A single runner with integer stats and a life flag."""

    __slots__ = ("sid", "char", "zone", "hp", "max_hp", "stam", "max_stam",
                 "atk", "deff", "supply", "score", "alive")

    def __init__(self, sid, char, zone):
        hp, stam, atk, deff = CHARS[char]
        self.sid = sid
        self.char = char
        self.zone = zone
        self.hp = hp
        self.max_hp = hp
        self.stam = stam
        self.max_stam = stam
        self.atk = atk
        self.deff = deff
        self.supply = 0
        self.score = 0
        self.alive = True

    def status(self):
        return "ALIVE" if self.alive else "DOWN"

    def take_damage(self, amount):
        """Apply non-negative damage and flag a downed runner at zero hp."""
        if amount <= 0 or not self.alive:
            return 0
        self.hp -= amount
        if self.hp <= 0:
            self.hp = 0
            self.alive = False
        return amount

    def heal(self, amount):
        if amount <= 0:
            return
        self.hp = min(self.max_hp, self.hp + amount)

    def spend(self, amount):
        if self.stam < amount:
            raise ParseError("STAM")
        self.stam -= amount

    def regen(self, amount):
        self.stam = min(self.max_stam, self.stam + amount)


class World:
    """Holds survivors, per-zone threat and the undo stack."""

    def __init__(self):
        self.tick = 0
        self.survivors = []
        self.index = {}
        self.threat = [(z * 3) % 7 + 2 for z in range(ZONE_COUNT)]
        self.escaped = 0
        self.snaps = []

    def alive_count(self):
        total = 0
        for s in self.survivors:
            if s.alive:
                total += 1
        return total

    def create(self, sid, char, zone):
        """Insert a new alive survivor with a unique id."""
        if sid in self.index:
            raise ParseError("DUP")
        if len(self.survivors) >= MAX_SURVIVORS:
            raise ParseError("CAP")
        survivor = Survivor(sid, char, zone)
        self.index[sid] = len(self.survivors)
        self.survivors.append(survivor)
        return survivor

    def find(self, sid):
        """Return an active survivor or raise NOID."""
        if sid not in self.index:
            raise ParseError("NOID")
        return self.survivors[self.index[sid]]

    def remove(self, sid):
        """Delete a survivor and rebuild the positional index."""
        if sid not in self.index:
            raise ParseError("NOID")
        survivor = self.survivors.pop(self.index[sid])
        self.index = {}
        for pos in range(len(self.survivors)):
            self.index[self.survivors[pos].sid] = pos
        return survivor
