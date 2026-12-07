"""Solar-system constants, mission entity and value calculations."""
from dataclasses import dataclass

BODIES = {
    "MERCURY": {"dist": 10, "base": 12}, "VENUS": {"dist": 20, "base": 18},
    "EARTH": {"dist": 30, "base": 20}, "MOON": {"dist": 35, "base": 15},
    "MARS": {"dist": 45, "base": 25}, "JUPITER": {"dist": 70, "base": 40},
    "IO": {"dist": 75, "base": 30}, "EUROPA": {"dist": 78, "base": 35},
    "SATURN": {"dist": 95, "base": 45}, "TITAN": {"dist": 100, "base": 38},
    "URANUS": {"dist": 120, "base": 50}, "NEPTUNE": {"dist": 145, "base": 55},
}
MODES = {"ORBIT": 5000, "LAND": 10000, "DEEP": 15000}
UPGRADE_COSTS = {"FUEL": 100, "HULL": 80, "LAB": 150}
FULL_HULL = 100


@dataclass
class Mission:
    """Mutable explorer state; snapshots use clone()."""
    mid: str
    at: str
    fuel: int
    fuel_max: int
    hull: int
    hull_max: int
    credits: int
    lab: int = 0
    science: int = 0
    scans: int = 0
    alerts: int = 0

    def clone(self):
        """Return a detached copy for journal snapshots."""
        return Mission(self.mid, self.at, self.fuel, self.fuel_max, self.hull,
                       self.hull_max, self.credits, self.lab, self.science,
                       self.scans, self.alerts)


def build_mission(mid, at, fuel, hull, credits):
    """Construct a mission with a fuel reserve and full hull capacity."""
    return Mission(mid, at, fuel, max(fuel, 40), hull, FULL_HULL, credits)


def route_cost(origin, target):
    """Integer fuel charge between two canonical bodies."""
    delta = abs(BODIES[origin]["dist"] - BODIES[target]["dist"])
    return max(2, delta // 3)


def scan_gain(body, mode, lab):
    """Rounded science points, including the laboratory percentage bonus."""
    base_gain = BODIES[body]["base"] * MODES[mode] // 10000
    return base_gain + base_gain * lab * 10 // 100


def deep_damage(body):
    """Hull damage imposed by a DEEP scan at a body."""
    return BODIES[body]["base"] // 20
