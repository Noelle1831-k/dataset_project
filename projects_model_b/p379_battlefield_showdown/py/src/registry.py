"""Indexed combatant repository and aggregate battle counters."""
import domain


class Registry:
    """Owns the live unit index, objective zones and battle tick."""

    def __init__(self):
        self.units = {}
        self.zones = {name: domain.initial_zone() for name in domain.ZONE_NAMES}
        self.tick = 0

    def add(self, unit):
        """Insert a unit by normalized callsign."""
        if unit.callsign in self.units:
            return False
        self.units[unit.callsign] = unit
        return True

    def get(self, callsign):
        """Look up a live unit without case ambiguity."""
        return self.units.get(callsign)

    def all_units(self):
        """Return units in stable callsign order."""
        return [self.units[key] for key in sorted(self.units)]

    def active_count(self):
        """Count combatants still able to act."""
        total = 0
        for unit in self.units.values():
            if unit.status == domain.STATUS_ACTIVE:
                total += 1
        return total

    def team_units(self, team):
        """Return a stable team roster."""
        roster = []
        for unit in self.all_units():
            if unit.team == team:
                roster.append(unit)
        return roster

    def export_state(self):
        """Create an unaliased journal snapshot of all mutable state."""
        return {
            "tick": self.tick,
            "units": [domain.clone_unit(u) for u in self.all_units()],
            "zones": domain.clone_zones(self.zones),
        }

    def restore(self, snapshot):
        """Replace live state with a prior journal snapshot."""
        self.tick = snapshot["tick"]
        self.units = {unit.callsign: domain.clone_unit(unit)
                      for unit in snapshot["units"]}
        self.zones = domain.clone_zones(snapshot["zones"])

    def reset(self):
        """Return the repository to its opening neutral state."""
        self.units = {}
        self.zones = {name: domain.initial_zone() for name in domain.ZONE_NAMES}
        self.tick = 0
