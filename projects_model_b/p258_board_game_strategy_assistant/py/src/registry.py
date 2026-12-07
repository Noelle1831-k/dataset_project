"""Indexed repository for units plus aggregate state counters."""

from domain import ACTIVE, ROUTED, unit_from_payload, unit_payload


class Repository:
    """Owns the mutable board state and its lookup indexes."""

    def __init__(self):
        self.units = {}
        self.theater = None
        self.target = 0
        self.initialized = False
        self.mutations = 0

    def reset(self, theater, target):
        """Clear history and establish a new scenario."""
        self.units = {}
        self.theater = theater
        self.target = target
        self.initialized = True
        self.mutations = 0

    def add(self, unit):
        """Insert a unit that has already passed duplicate validation."""
        self.units[unit.uid] = unit
        self.mutations += 1

    def get(self, uid):
        """Look up a unit by id, returning None when absent."""
        return self.units.get(uid)

    def exists(self, uid):
        """Fast membership check used by deployment policy."""
        return uid in self.units

    def all_units(self):
        """Return units in canonical id order."""
        return [self.units[key] for key in sorted(self.units)]

    def counts(self):
        """Return total, active, and routed unit counts."""
        total = len(self.units)
        active = sum(1 for unit in self.units.values() if unit.status == ACTIVE)
        return total, active, total - active

    def snapshot(self):
        """Serialize a complete, detached state image."""
        return {
            "theater": self.theater,
            "target": self.target,
            "initialized": self.initialized,
            "mutations": self.mutations,
            "units": [unit_payload(self.units[key])
                      for key in sorted(self.units)],
        }

    def restore(self, state):
        """Replace the repository with a previously captured image."""
        self.theater = state["theater"]
        self.target = state["target"]
        self.initialized = state["initialized"]
        self.mutations = state["mutations"]
        self.units = {
            payload["uid"]: unit_from_payload(payload)
            for payload in state["units"]
        }

    def faction_units(self, faction):
        """Select units belonging to one faction."""
        return [unit for unit in self.all_units()
                if unit.faction == faction]

    def status_count(self, status):
        """Count units matching a public status label."""
        return sum(1 for unit in self.units.values()
                   if unit.status == status)

    def routed_count(self):
        """Convenience counter used by reports and tests."""
        return self.status_count(ROUTED)
