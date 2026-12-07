"""Domain entities, terrain constants and the integer race-time model."""

from dataclasses import dataclass

from lexer import BAD_ARG

CLASSES = ("buggy", "truck", "rally")
STAGES = ("gravel", "mud", "rock", "sand", "snow")

# power basis points, grip basis points for each terrain
TERRAIN = {
    "gravel": (10000, 9000),
    "mud": (8500, 7000),
    "rock": (9000, 7500),
    "sand": (9500, 6500),
    "snow": (8000, 6000),
}

# class -> (power bonus, grip bonus)
CLASS_MODS = {
    "buggy": (0, 8),
    "truck": (6, 0),
    "rally": (3, 3),
}

MAX_RIGS = 200
MAX_RESULTS = 800
FRAGILE_LIMIT = 40
FRAGILE_PENALTY = 50


@dataclass
class Vehicle:
    """A rugged rig with clamped performance attributes."""

    vid: str
    cls: str
    power: int
    grip: int
    durability: int

    def render(self):
        """Canonical one-line vehicle description."""
        return "VEHICLE vid=%s class=%s power=%d grip=%d durability=%d" % (
            self.vid, self.cls, self.power, self.grip, self.durability)

    def effective(self, stage):
        """Terrain-adjusted (power, grip) pair using basis points."""
        power_bp, grip_bp = TERRAIN[stage]
        bonus_p, bonus_g = CLASS_MODS[self.cls]
        raw_power = _clamp(self.power + bonus_p)
        raw_grip = _clamp(self.grip + bonus_g)
        return raw_power * power_bp // 10000, raw_grip * grip_bp // 10000


def _clamp(value):
    """Clamp an attribute into the legal 0..100 band."""
    if value < 0:
        return 0
    if value > 100:
        return 100
    return value


def build_vehicle(vid, cls, power, grip, durability):
    """Validate class and attribute ranges, then materialise a Vehicle."""
    if cls not in CLASSES:
        return None, BAD_ARG
    for value in (power, grip, durability):
        if value < 0 or value > 100:
            return None, BAD_ARG
    return Vehicle(vid, cls, power, grip, durability), None


def race_time(vehicle, stage):
    """Deterministic integer race time; lower is faster."""
    if stage not in TERRAIN:
        return None
    eff_power, eff_grip = vehicle.effective(stage)
    score = 2 * eff_power + eff_grip + vehicle.durability // 5
    total = 1000000 // (score + 100) + 100
    if vehicle.durability < FRAGILE_LIMIT:
        total += FRAGILE_PENALTY
    return total
