"""Indexed alien repository and aggregate counters."""
from collections import OrderedDict

from domain import Alien


class Registry:
    """Ordered repository keyed by monotonic alien identifiers."""

    MAX_ALIENS = 20

    def __init__(self):
        self.items = OrderedDict()
        self.next_id = 1

    def reset(self):
        """Forget every invader and reset the identifier sequence."""
        self.items.clear()
        self.next_id = 1

    def add(self, alien):
        """Insert an alien and advance the identifier sequence."""
        self.items[alien.aid] = alien
        self.next_id = max(self.next_id, alien.aid + 1)
        return alien

    def get(self, aid):
        """Look up an alien, returning None when absent."""
        return self.items.get(aid)

    def all_sorted(self):
        """Return every alien in identifier order."""
        return [self.items[key] for key in sorted(self.items)]

    def alive_sorted(self):
        """Return living aliens in identifier order."""
        return [alien for alien in self.all_sorted() if alien.alive]

    def count(self):
        """Total registered alien count."""
        return len(self.items)

    def alive_count(self):
        """Count of aliens still in play."""
        return sum(1 for alien in self.items.values() if alien.alive)

    def hp_total(self):
        """Sum of current hit points."""
        total = 0
        for alien in self.items.values():
            total += alien.hp
        return total

    def export(self):
        """Create a detached snapshot of repository data."""
        rows = []
        for alien in self.all_sorted():
            rows.append({"aid": alien.aid, "kind": alien.kind, "x": alien.x,
                         "hp": alien.hp, "max_hp": alien.max_hp,
                         "points": alien.points, "alive": alien.alive})
        return {"rows": rows, "next_id": self.next_id}

    def restore(self, payload):
        """Restore alien rows captured by export()."""
        self.items.clear()
        for row in payload["rows"]:
            alien = Alien(**row)
            self.items[alien.aid] = alien
        self.next_id = payload["next_id"]
