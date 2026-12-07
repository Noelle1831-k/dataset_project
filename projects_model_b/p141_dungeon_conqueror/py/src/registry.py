"""Indexed hero repository with aggregate counters."""

import domain


class Repository:
    """Ordered hero store keyed by numeric id; owns the run's depth budget."""

    def __init__(self):
        self.heroes = {}
        self.next_id = 1
        self.depth = 10

    def clear(self, depth=10):
        """Wipe every hero and reset the id generator."""
        self.heroes = {}
        self.next_id = 1
        self.depth = depth

    def add(self, name, klass):
        """Register a hero and return it, or None when the roster is full."""
        if len(self.heroes) >= domain.MAX_HEROES:
            return None
        hero = domain.build_hero(self.next_id, name, klass)
        self.heroes[hero.hid] = hero
        self.next_id += 1
        return hero

    def get(self, hid):
        """Lookup helper; returns None for unknown ids."""
        return self.heroes.get(hid)

    def remove(self, hid):
        """Delete a hero, returning True when something was removed."""
        if hid not in self.heroes:
            return False
        del self.heroes[hid]
        return True

    def all(self):
        """Every hero in ascending id order."""
        ids = sorted(self.heroes.keys())
        rows = []
        for hid in ids:
            rows.append(self.heroes[hid])
        return rows

    def count(self):
        """Number of live heroes."""
        return len(self.heroes)

    def total_gold(self):
        """Sum of gold carried by the whole party."""
        total = 0
        for hero in self.all():
            total += hero.gold
        return total

    def is_full(self):
        """Roster capacity guard used before registering."""
        return len(self.heroes) >= domain.MAX_HEROES

    def export(self):
        """Return an immutable snapshot of the whole repository."""
        rows = []
        for hero in self.all():
            rows.append(hero.snapshot())
        return (tuple(rows), self.next_id, self.depth)

    def load(self, snapshot):
        """Restore the repository from an exported snapshot."""
        rows, next_id, depth = snapshot
        self.heroes = {}
        for row in rows:
            hero = domain.restore_hero(row)
            self.heroes[hero.hid] = hero
        self.next_id = next_id
        self.depth = depth
