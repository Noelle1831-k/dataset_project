"""Domain entities and invariant helpers for Laser Defender."""

MAX_ENEMIES = 64
MAX_SNAPSHOTS = 32
HULL_LIMIT = 100
BARRIER_LIMIT = 100
CHARGE_LIMIT = 5
MODES = ("RAISE", "DEFLECT", "RECHARGE")
REPORTS = ("STATE", "SCORE", "STATS", "LANES", "LOG")


class Enemy:
    """A hostile craft with combat and movement attributes."""

    def __init__(self, ident, hp, armor, lane, speed):
        self.ident = ident
        self.hp = hp
        self.max_hp = hp
        self.armor = armor
        self.lane = lane
        self.speed = speed
        self.distance = 12 + lane

    def clone(self):
        copy = Enemy(self.ident, self.max_hp, self.armor, self.lane, self.speed)
        copy.hp = self.hp
        copy.distance = self.distance
        return copy


class State:
    """Complete mutable simulation state."""

    def __init__(self):
        self.sector = "-"
        self.difficulty = 0
        self.initialized = False
        self.tick = 0
        self.hull = HULL_LIMIT
        self.barrier = 0
        self.charges = 0
        self.laser = 1
        self.shield_level = 1
        self.score = 0
        self.kills = 0
        self.breaches = 0
        self.shots = 0
        self.hits = 0
        self.damage = 0
        self.undo_ops = 0
        self.game_over = False
        self.enemies = []
        self.total_spawned = 0
        self.total_removed = 0
        self.deflects = 0
        self.salvage = 0

    def reset(self, sector, difficulty):
        fresh = State()
        fresh.sector = sector
        fresh.difficulty = difficulty
        fresh.initialized = True
        return fresh

    def clone(self):
        copy = State()
        copy.sector = self.sector
        copy.difficulty = self.difficulty
        copy.initialized = self.initialized
        copy.tick = self.tick
        copy.hull = self.hull
        copy.barrier = self.barrier
        copy.charges = self.charges
        copy.laser = self.laser
        copy.shield_level = self.shield_level
        copy.score = self.score
        copy.kills = self.kills
        copy.breaches = self.breaches
        copy.shots = self.shots
        copy.hits = self.hits
        copy.damage = self.damage
        copy.undo_ops = self.undo_ops
        copy.game_over = self.game_over
        copy.enemies = [item.clone() for item in self.enemies]
        copy.total_spawned = self.total_spawned
        copy.total_removed = self.total_removed
        copy.deflects = self.deflects
        copy.salvage = self.salvage
        return copy

    def active(self):
        return self.initialized and not self.game_over
