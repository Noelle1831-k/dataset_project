"""Travel-leg entities, modes, bounds, and invariant checks."""
from dataclasses import dataclass, replace

MODES = ("WALK", "BUS", "METRO", "TAXI", "BIKE")
MODE_SET = set(MODES)
ROUTE_FIELDS = ("minutes", "km", "cost", "safety")
LIMITS = {
    "minutes": (1, 1440),
    "km": (1, 10000),
    "cost": (0, 100000),
    "safety": (0, 100),
}


@dataclass
class Route:
    """A directed, weighted travel leg."""
    rid: str
    src: str
    dst: str
    mode: str
    minutes: int
    km: int
    cost: int
    safety: int

    def clone(self):
        """Return an independent copy suitable for journal snapshots."""
        return replace(self)

    def key(self):
        return (self.minutes, self.rid)


def valid_mode(mode):
    """Return True for a supported transportation mode."""
    return mode in MODE_SET


def value_in_bounds(field, value):
    """Check an integer against the field's inclusive limits."""
    low, high = LIMITS[field]
    return low <= value <= high


def build_route(rid, src, dst, mode, minutes, km, cost, safety):
    """Build a route or return an explicit error code."""
    if src == dst:
        return None, "ERR ARG"
    if not valid_mode(mode):
        return None, "ERR MODE"
    for field, value in (("minutes", minutes), ("km", km),
                         ("cost", cost), ("safety", safety)):
        if value is None:
            return None, "ERR BOUNDS"
        if not value_in_bounds(field, value):
            return None, "ERR BOUNDS"
    route = Route(rid, src, dst, mode, minutes, km, cost, safety)
    return route, None


def replace_route(route, field, value):
    """Return a new route with one validated field replaced."""
    if field == "mode":
        if not valid_mode(value):
            return None, "ERR MODE"
        return replace(route, mode=value), None
    if field not in LIMITS:
        return None, "ERR FIELD"
    if value is None or not value_in_bounds(field, value):
        return None, "ERR BOUNDS"
    return replace(route, **{field: value}), None
