"""Indexed formation repository with aggregate counters."""

from lexer import LexError


class Registry:
    """Holds every formation in deployment order plus the board counters."""

    def __init__(self):
        self.zones = 0
        self.tick = 0
        self.next_seq = 1
        self.units = []

    def reset(self, zones):
        """Wipe the board and restart identifiers at U1."""
        self.zones = zones
        self.tick = 0
        self.next_seq = 1
        self.units = []

    def initialized(self):
        return self.zones > 0

    def size(self):
        return len(self.units)

    def append(self, unit):
        """Register a freshly deployed formation."""
        self.units.append(unit)
        self.next_seq = unit.seq + 1

    def find(self, uid):
        """Lookup an active formation by identifier, None when absent."""
        for unit in self.units:
            if unit.uid == uid and unit.active:
                return unit
        return None

    def require(self, uid):
        unit = self.find(uid)
        if unit is None:
            raise LexError("NOT_FOUND")
        return unit

    def active_units(self):
        found = []
        for unit in self.units:
            if unit.active:
                found.append(unit)
        return found

    def active_count(self):
        total = 0
        for unit in self.units:
            if unit.active:
                total += 1
        return total

    def zone_count(self, zone):
        total = 0
        for unit in self.units:
            if unit.active and unit.zone == zone:
                total += 1
        return total

    def total_str(self, side=None):
        total = 0
        for unit in self.units:
            if unit.active and (side is None or unit.side == side):
                total += unit.str
        return total

    def total_morale(self, side=None):
        total = 0
        for unit in self.units:
            if unit.active and (side is None or unit.side == side):
                total += unit.morale
        return total

    def snapshot(self):
        """Deep copy of the whole board for the rollback journal."""
        return {
            "zones": self.zones,
            "tick": self.tick,
            "next_seq": self.next_seq,
            "units": [unit.clone() for unit in self.units],
        }

    def restore(self, snap):
        """Reinstate a previously recorded board snapshot."""
        self.zones = snap["zones"]
        self.tick = snap["tick"]
        self.next_seq = snap["next_seq"]
        self.units = [unit.clone() for unit in snap["units"]]
