"""Indexed unit repository and army-level aggregate counters."""

from domain import MAX_UNITS, SIDES


class Registry:
    """Owns battlefield dimensions, units, and per-side combat totals."""

    def __init__(self):
        self.initialized = False
        self.width = 0
        self.height = 0
        self.units = {}
        self.reset_totals()

    def reset_totals(self):
        self.totals = {}
        for side in SIDES:
            self.totals[side] = {"score": 0, "kills": 0, "damage": 0}

    def initialize(self, width, height):
        self.initialized = True
        self.width = width
        self.height = height
        self.units = {}
        self.reset_totals()

    def add(self, unit):
        self.units[unit.uid] = unit

    def get(self, uid):
        return self.units.get(uid)

    def full(self):
        return len(self.units) >= MAX_UNITS

    def occupant_at(self, x, y, exclude=None):
        for unit in self.units.values():
            if unit.active and unit.uid != exclude and unit.x == x and unit.y == y:
                return unit.uid
        return None

    def active_count(self, side=None):
        return sum(1 for unit in self.units.values()
                   if unit.active and (side is None or unit.side == side))

    def score_line(self, side):
        total = self.totals[side]
        return (side, total["score"], total["kills"], total["damage"],
                self.active_count(side))

    def snapshot(self):
        """Return an independent copy suitable for journal replay."""
        clones = {uid: unit.clone() for uid, unit in self.units.items()}
        totals = {side: dict(values) for side, values in self.totals.items()}
        return {
            "width": self.width,
            "height": self.height,
            "units": clones,
            "totals": totals,
            "initialized": self.initialized,
        }

    def restore(self, snapshot):
        self.width = snapshot["width"]
        self.height = snapshot["height"]
        self.units = {uid: unit.clone()
                      for uid, unit in snapshot["units"].items()}
        self.totals = {side: dict(values)
                       for side, values in snapshot["totals"].items()}
        self.initialized = snapshot["initialized"]
