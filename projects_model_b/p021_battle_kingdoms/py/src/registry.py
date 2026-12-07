"""Indexed kingdom repository and its aggregate counters."""
from domain import STATUS_ACTIVE, STATUS_FALLEN


class Registry:
    """Insertion-ordered store of kingdoms with an explicit tick clock."""

    def __init__(self):
        self.kingdoms = {}
        self.tick = 0

    def size(self):
        """Return the number of registered kingdoms."""
        return len(self.kingdoms)

    def lookup(self, name):
        """Return the kingdom for a canonical name, or None when unknown."""
        return self.kingdoms.get(name)

    def insert(self, kingdom):
        """Insert a validated kingdom and refuse silent overwrites."""
        if kingdom.name in self.kingdoms:
            return False
        if not kingdom.invariants_hold():
            return False
        self.kingdoms[kingdom.name] = kingdom
        return True

    def names(self):
        """Return every kingdom name in ascending lexicographic order."""
        return sorted(self.kingdoms.keys())

    def all(self):
        """Return kingdoms ordered by name for stable rendering."""
        return [self.kingdoms[name] for name in self.names()]

    def tally(self):
        """Aggregate counts, resources, troops and prestige across the realm."""
        totals = {
            "kingdoms": 0,
            "active": 0,
            "fallen": 0,
            "gold": 0,
            "wood": 0,
            "stone": 0,
            "troops": 0,
            "power": 0,
            "raids_won": 0,
            "raids_lost": 0,
        }
        for kingdom in self.kingdoms.values():
            totals["kingdoms"] += 1
            if kingdom.status == STATUS_ACTIVE:
                totals["active"] += 1
            elif kingdom.status == STATUS_FALLEN:
                totals["fallen"] += 1
            totals["gold"] += kingdom.gold
            totals["wood"] += kingdom.wood
            totals["stone"] += kingdom.stone
            totals["troops"] += kingdom.total_troops()
            totals["power"] += kingdom.power()
            totals["raids_won"] += kingdom.raids_won
            totals["raids_lost"] += kingdom.raids_lost
        return totals

    def snapshot(self):
        """Freeze the whole repository into a journal-safe dictionary."""
        frozen = {name: kingdom.clone() for name, kingdom in self.kingdoms.items()}
        return {"tick": self.tick, "kingdoms": frozen}

    def restore(self, frozen):
        """Reinstate a previously captured snapshot, tick included."""
        self.tick = frozen["tick"]
        self.kingdoms = {name: kingdom.clone() for name, kingdom in frozen["kingdoms"].items()}

    def verify(self):
        """Check every stored entity against the domain invariants."""
        for kingdom in self.kingdoms.values():
            if not kingdom.invariants_hold():
                return False
        return True
