"""Indexed repository for city buildings and aggregate counters."""

from domain import KIND_ORDER, MAX_BUILDINGS


class Registry:
    """Mutable city-state owner with stable identifier lookup."""

    def __init__(self):
        self.state = {"active": False, "tick": 0, "treasury": 0, "population": 0,
                      "happiness": 50, "buildings": {}}

    def reset(self, budget):
        """Activate a fresh city and discard prior entities."""
        from domain import new_state
        self.state = new_state(budget)

    def active(self):
        return bool(self.state.get("active"))

    def snapshot(self):
        """Deep-copy serializable state without reflection."""
        lots = {}
        for ident, building in self.state["buildings"].items():
            lots[ident] = building.clone()
        return {
            "active": self.state["active"],
            "tick": self.state["tick"],
            "treasury": self.state["treasury"],
            "population": self.state["population"],
            "happiness": self.state["happiness"],
            "buildings": lots,
        }

    def restore(self, snap):
        """Replace live state with a previously recorded snapshot."""
        self.state = self.snapshot_from(snap)

    @staticmethod
    def snapshot_from(snap):
        lots = {}
        for ident, building in snap["buildings"].items():
            lots[ident] = building.clone()
        return {
            "active": snap["active"],
            "tick": snap["tick"],
            "treasury": snap["treasury"],
            "population": snap["population"],
            "happiness": snap["happiness"],
            "buildings": lots,
        }

    def get(self, ident):
        return self.state["buildings"].get(ident)

    def add(self, building):
        if len(self.state["buildings"]) >= MAX_BUILDINGS:
            return False
        self.state["buildings"][building.ident] = building
        return True

    def remove(self, ident):
        return self.state["buildings"].pop(ident, None)

    def count(self):
        return len(self.state["buildings"])

    def ordered(self):
        """All lots in canonical identifier order."""
        return [self.state["buildings"][key] for key in sorted(self.state["buildings"])]

    def totals(self):
        """Accumulate capacity, jobs, taxes, and upkeep in one pass."""
        result = {"capacity": 0, "jobs": 0, "tax": 0, "upkeep": 0}
        for building in self.state["buildings"].values():
            from domain import (building_capacity, building_jobs,
                                building_tax, building_upkeep)
            result["capacity"] += building_capacity(building)
            result["jobs"] += building_jobs(building)
            result["tax"] += building_tax(building)
            result["upkeep"] += building_upkeep(building)
        return result

    def kind_counts(self):
        """Count active lots for each canonical kind."""
        counts = {kind: 0 for kind in KIND_ORDER}
        for building in self.state["buildings"].values():
            counts[building.kind] += 1
        return counts
