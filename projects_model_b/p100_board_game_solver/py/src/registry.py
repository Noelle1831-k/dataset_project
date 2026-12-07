"""Indexed repository for board units and occupancy lookups."""

from domain import Unit


class Registry:
    """Dictionary-backed unit index with aggregate counters."""

    def __init__(self):
        self.units = {}

    def clear(self):
        """Drop every registered unit."""
        self.units = {}

    def add(self, unit):
        """Insert a new unit after duplicate and capacity checks."""
        if unit.uid in self.units or len(self.units) >= 64:
            return False
        self.units[unit.uid] = unit
        return True

    def get(self, uid):
        """Find a unit by canonical identifier."""
        return self.units.get(uid)

    def ordered(self):
        """Return all units sorted by ascending identifier."""
        return [self.units[key] for key in sorted(self.units)]

    def occupied(self, r, c, ignore=None):
        """Report whether another unit stands on the requested tile."""
        for unit in self.units.values():
            if unit.uid != ignore and unit.r == r and unit.c == c:
                return True
        return False

    def snapshot(self):
        """Create detached plain-data copies of every unit."""
        result = []
        for unit in self.ordered():
            result.append({
                "uid": unit.uid, "team": unit.team, "r": unit.r, "c": unit.c,
                "power": unit.power, "cost": unit.cost, "moves": unit.moves,
                "claimed": unit.claimed,
            })
        return result

    def restore(self, rows):
        """Replace the index from a list of plain unit records."""
        self.units = {}
        for row in rows:
            unit = Unit(row["uid"], row["team"], row["r"], row["c"],
                        row["power"], row["cost"], row["moves"], row["claimed"])
            self.units[unit.uid] = unit

    def team_count(self, team):
        """Count units belonging to one team."""
        total = 0
        for unit in self.units.values():
            if unit.team == team:
                total += 1
        return total
