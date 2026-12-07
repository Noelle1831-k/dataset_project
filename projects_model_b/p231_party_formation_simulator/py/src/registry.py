"""Indexed hero repository with uniqueness and aggregate counters."""

from domain import DomainError, Hero


class Registry:
    """Owns hero records and exposes small indexed lookup helpers."""

    def __init__(self):
        self.heroes = {}

    def add(self, hero):
        """Insert a hero, rejecting an existing identifier."""
        if hero.hero_id in self.heroes:
            raise DomainError("ERR DUPLICATE")
        self.heroes[hero.hero_id] = hero
        return hero

    def require(self, hero_id):
        """Look up a hero or raise the canonical missing-record error."""
        hero = self.heroes.get(hero_id)
        if hero is None:
            raise DomainError("ERR NOT_FOUND")
        return hero

    def update(self, hero_id, power=None, synergy=None):
        """Apply optional stat changes to an existing hero."""
        hero = self.require(hero_id)
        if power is not None:
            hero.power = power
        if synergy is not None:
            hero.synergy = synergy
        return hero

    def remove(self, hero_id):
        """Delete a hero and return the previous record."""
        hero = self.require(hero_id)
        del self.heroes[hero_id]
        return hero

    def count_role(self, role):
        """Count registered heroes carrying a role."""
        return sum(1 for hero in self.heroes.values() if hero.role == role)

    def identifiers(self):
        """Return hero identifiers in stable lexical order."""
        return sorted(self.heroes.keys())

    def size(self):
        """Number of currently registered heroes."""
        return len(self.heroes)
