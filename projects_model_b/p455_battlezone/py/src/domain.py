"""Tank domain entities, immutable profiles and invariant helpers."""
from dataclasses import dataclass

PROFILES = {
    "light": {"hp": 60, "power": 12, "speed": 3},
    "medium": {"hp": 90, "power": 18, "speed": 2},
    "heavy": {"hp": 140, "power": 26, "speed": 1},
}


@dataclass
class Tank:
    """A mutable arena combatant with deterministic integer statistics."""
    ident: str
    kind: str
    x: int
    y: int
    hp: int
    max_hp: int
    power: int
    speed: int
    alive: bool = True
    kills: int = 0
    shots: int = 0
    score: int = 0

    def snapshot(self):
        """Return a detached copy used by journal frames."""
        return Tank(self.ident, self.kind, self.x, self.y, self.hp, self.max_hp,
                    self.power, self.speed, self.alive, self.kills, self.shots,
                    self.score)

    def render(self):
        """Render one canonical tank row."""
        return ("TANK id=%s kind=%s x=%d y=%d hp=%d kills=%d shots=%d score=%d"
                % (self.ident, self.kind, self.x, self.y, self.hp, self.kills,
                   self.shots, self.score))


def build_tank(ident, kind, x, y):
    """Build a fresh tank from a validated profile."""
    profile = PROFILES[kind]
    return Tank(ident, kind, x, y, profile["hp"], profile["hp"],
                profile["power"], profile["speed"])


def invariant_ok(tank, arena_size):
    """Check the core position and resource invariants."""
    return (0 <= tank.hp <= tank.max_hp and tank.speed > 0 and
            0 <= tank.x < arena_size and 0 <= tank.y < arena_size and
            tank.alive == (tank.hp > 0))
