"""Domain entities, limits, terrain rules and invariant helpers."""

from dataclasses import dataclass

TERRAINS = ("plains", "forest", "hills", "coast")
TERRAIN_MULTIPLIER = {"plains": 1000, "forest": 1200,
                      "hills": 1400, "coast": 1100}
ID_MIN, ID_MAX = 1, 99999
GARRISON_MIN, GARRISON_MAX = 0, 1000000
RESOURCE_MIN, RESOURCE_MAX = 0, 1000000
TECH_MIN, TECH_MAX = 0, 5000
OWNER_MIN, OWNER_MAX = 0, 2
TROOP_MIN, TROOP_MAX = 1, 200000
TOP_MIN, TOP_MAX = 1, 10


class DomainError(Exception):
    """A state or domain rule failure with a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Province:
    """A mutable province record in the empire registry."""

    pid: int
    terrain: str
    owner: int
    garrison: int
    resource: int
    tech: int

    def score(self):
        """Composite strength used by leaderboard ordering."""
        return self.garrison * 3 + self.resource * 2 + self.tech * 5

    def clone(self):
        """Copy fields so journal snapshots cannot alias live state."""
        return Province(self.pid, self.terrain, self.owner,
                        self.garrison, self.resource, self.tech)


def decode_terrain(token):
    """Normalize and validate a terrain word."""
    terrain = token.lower()
    if terrain not in TERRAINS:
        raise DomainError("ARG")
    return terrain


def terrain_multiplier(terrain):
    """Return the integer defence multiplier in basis points."""
    return TERRAIN_MULTIPLIER[terrain]


def build_province(pid, terrain, garrison, resource, tech, owner):
    """Construct a province after applying all field bounds."""
    if not ID_MIN <= pid <= ID_MAX:
        raise DomainError("RANGE")
    if not GARRISON_MIN <= garrison <= GARRISON_MAX:
        raise DomainError("RANGE")
    if not RESOURCE_MIN <= resource <= RESOURCE_MAX:
        raise DomainError("RANGE")
    if not TECH_MIN <= tech <= TECH_MAX:
        raise DomainError("RANGE")
    if not OWNER_MIN <= owner <= OWNER_MAX:
        raise DomainError("RANGE")
    return Province(pid, decode_terrain(terrain), owner,
                    garrison, resource, tech)


def ensure_troops(troops):
    """Validate a committed troop count."""
    if not TROOP_MIN <= troops <= TROOP_MAX:
        raise DomainError("RANGE")
