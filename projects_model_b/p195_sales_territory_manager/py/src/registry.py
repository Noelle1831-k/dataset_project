"""Indexed in-memory repository for representatives and territories."""

MAX_REPS = 4096
MAX_TERRITORIES = 4096


class Registry:
    """Owns entity maps and provides lookup plus aggregate counters."""

    def __init__(self):
        self.representatives = {}
        self.territories = {}

    def add_representative(self, rep):
        """Insert a representative unless its id is already present."""
        if rep.rep_id in self.representatives or len(self.representatives) >= MAX_REPS:
            return False
        self.representatives[rep.rep_id] = rep
        return True

    def get_representative(self, rep_id):
        """Look up a representative by its exact identifier."""
        return self.representatives.get(rep_id)

    def put_territory(self, territory):
        """Insert or replace a territory snapshot by id."""
        if territory.territory_id not in self.territories:
            if len(self.territories) >= MAX_TERRITORIES:
                return False
        self.territories[territory.territory_id] = territory
        return True

    def get_territory(self, territory_id):
        """Look up a territory by its exact identifier."""
        return self.territories.get(territory_id)

    def discard_territory(self, territory_id):
        """Remove a territory when present, without journaling."""
        self.territories.pop(territory_id, None)

    def all_territories(self):
        """Return territories in stable id order."""
        return [self.territories[key] for key in sorted(self.territories)]

    def counts(self):
        """Return representative and territory counts as a tuple."""
        return len(self.representatives), len(self.territories)
