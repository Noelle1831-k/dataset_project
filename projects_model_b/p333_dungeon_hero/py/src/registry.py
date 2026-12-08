"""Indexed hero repository and aggregate counters."""

from domain import copy_hero


class Registry:
    """Primary keyed store for live hero records."""

    def __init__(self):
        self.heroes = {}
        self.registrations = 0
        self.actions = 0
        self.rollbacks = 0

    def add(self, hero):
        """Insert a fresh hero unless the identifier is already occupied."""
        if hero["id"] in self.heroes:
            return False
        self.heroes[hero["id"]] = copy_hero(hero)
        self.registrations += 1
        return True

    def get(self, hero_id):
        """Look up a record by identifier."""
        return self.heroes.get(hero_id)

    def replace(self, hero):
        """Install a replayed snapshot at the same key."""
        self.heroes[hero["id"]] = copy_hero(hero)

    def count(self):
        """Return the current roster size."""
        return len(self.heroes)

    def ordered(self):
        """Return all records with identifiers in ascending ASCII order."""
        return [self.heroes[key] for key in sorted(self.heroes.keys())]

    def note_action(self):
        """Count a successful state-changing turn."""
        self.actions += 1

    def note_rollback(self):
        """Count a successful replay."""
        self.rollbacks += 1

    def status_counts(self):
        """Aggregate the roster by lifecycle status."""
        result = {"active": 0, "wounded": 0, "fallen": 0}
        for hero in self.heroes.values():
            result[hero["status"]] += 1
        return result
