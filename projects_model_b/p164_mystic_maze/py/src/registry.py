"""Indexed hero repository with aggregate counters."""


class Registry:
    """Insertion-ordered hero store keyed by unique identifier."""

    def __init__(self):
        self._heroes = {}

    def add(self, hero):
        self._heroes[hero.hero_id] = hero

    def find(self, hero_id):
        return self._heroes.get(hero_id)

    def has(self, hero_id):
        return hero_id in self._heroes

    def count(self):
        return len(self._heroes)

    def heroes(self):
        return list(self._heroes.values())

    def snapshot(self):
        """Capture an independent copy of every hero for the journal."""
        return [hero.clone() for hero in self._heroes.values()]

    def restore(self, heroes):
        self._heroes = {}
        for hero in heroes:
            self._heroes[hero.hero_id] = hero.clone()
