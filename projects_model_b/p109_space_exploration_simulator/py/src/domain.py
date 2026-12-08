"""Planet entities, bounds, upgrades, status rules, and score arithmetic."""
from dataclasses import dataclass

KIND_DEFAULTS = {"rocky": (6, 1), "gas": (8, 1), "ice": (4, 1)}
FIELD_LIMITS = {
    "resource": (0, 100),
    "danger": (0, 100),
    "civ": (0, 100),
    "fleet": (0, 100),
    "tech": (0, 20),
}
SEARCH_OPS = ("lt", "le", "gt", "ge", "eq")
KINDS = tuple(KIND_DEFAULTS)
STATUS_ORDER = ("THRIVING", "STABLE", "FRAGILE", "HAZARD")


@dataclass
class Planet:
    """A mutable colony record held by the repository."""
    pid: str
    kind: str
    resource: int
    danger: int
    civ: int
    fleet: int
    tech: int

    def clone(self):
        """Return a detached copy suitable for a snapshot."""
        return Planet(self.pid, self.kind, self.resource, self.danger,
                      self.civ, self.fleet, self.tech)


def make_planet(pid, kind, resource, danger, civ):
    """Build a registered colony with kind-specific starting fleet and tech."""
    fleet, tech = KIND_DEFAULTS[kind]
    return Planet(pid, kind, resource, danger, civ, fleet, tech)


def score_of(planet):
    """Return the non-negative exploration score."""
    return (100 + 3 * planet.resource + 2 * planet.civ
            - 2 * planet.danger + 4 * planet.fleet + 6 * planet.tech)


def status_of(planet):
    """Classify a colony using ordered, inclusive thresholds."""
    if planet.danger >= 70:
        return "HAZARD"
    if planet.resource >= 60 and planet.civ >= 50:
        return "THRIVING"
    if planet.resource < 20 or planet.civ < 20:
        return "FRAGILE"
    return "STABLE"


def field_value(planet, field):
    """Read a searchable statistic by its canonical field name."""
    if field == "score":
        return score_of(planet)
    return getattr(planet, field)


def upgrade_value(planet, field, amount):
    """Compute a proposed stat, returning None when it escapes its bounds."""
    low, high = FIELD_LIMITS[field]
    proposed = field_value(planet, field) + amount
    if proposed < low or proposed > high:
        return None
    return proposed


def is_valid_int(value, field):
    """Check a proposed statistic against the field bounds."""
    low, high = FIELD_LIMITS[field]
    return not (value < low or value > high)
