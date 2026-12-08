"""Route entities, mode metadata and invariant checks."""

MODES = ("BUS", "TRAIN", "CAR", "WALK", "BIKE")
MODE_CLASS = {
    "BUS": "PUBLIC",
    "TRAIN": "PUBLIC",
    "CAR": "PRIVATE",
    "WALK": "ACTIVE",
    "BIKE": "ACTIVE",
}
DIST_MIN, DIST_MAX = 1, 1000000
DUR_MIN, DUR_MAX = 1, 100000
COST_MIN, COST_MAX = 0, 10000000
SCORE_CAP = 10000
FIELD_MAP = {"dist": "dist_m", "dur": "dur_min", "cost": "cost_cents"}


class Route:
    """A single planned route with immutable identity and mutable metrics."""

    __slots__ = ("rid", "mode", "dist_m", "dur_min", "cost_cents")

    def __init__(self, rid, mode, dist_m, dur_min, cost_cents):
        self.rid = rid
        self.mode = mode
        self.dist_m = dist_m
        self.dur_min = dur_min
        self.cost_cents = cost_cents

    def field(self, name):
        """Read a metric by its protocol field name."""
        if name == "dist":
            return self.dist_m
        if name == "dur":
            return self.dur_min
        return self.cost_cents

    def assign(self, name, value):
        """Write a metric by its protocol field name."""
        if name == "dist":
            self.dist_m = value
        elif name == "dur":
            self.dur_min = value
        else:
            self.cost_cents = value

    def snapshot(self):
        """Return the compact tuple stored in journal snapshots."""
        return (self.mode, self.dist_m, self.dur_min, self.cost_cents)


def build_route(values):
    """Build a route from decoded fields, assuming bounds already checked."""
    return Route(values["id"], values["mode"], values["dist"], values["dur"], values["cost"])


def efficiency(route):
    """Integer efficiency score in 0..10000 basis points."""
    denom = route.dur_min * 1000 + route.cost_cents * 10 + 1
    raw = (route.dist_m * 10000) // denom
    if raw > SCORE_CAP:
        return SCORE_CAP
    return raw


def mode_class(mode):
    """Classify a mode as PUBLIC, PRIVATE or ACTIVE."""
    return MODE_CLASS[mode]


def invariant_ok(route):
    """Re-check the structural invariants of a route."""
    if route.mode not in MODES:
        return False
    if route.dist_m < DIST_MIN or route.dist_m > DIST_MAX:
        return False
    if route.dur_min < DUR_MIN or route.dur_min > DUR_MAX:
        return False
    if route.cost_cents < COST_MIN or route.cost_cents > COST_MAX:
        return False
    return True


def rebuild_route(rid, snap):
    """Recreate a route from a journal snapshot tuple."""
    return Route(rid, snap[0], snap[1], snap[2], snap[3])
