"""Indexed contact repository with aggregate counters."""
from domain import build_alien


class Registry:
    """Stores contacts by identity while retaining destroyed targets."""
    def __init__(self):
        self.reset()

    def reset(self):
        """Clear all contacts and restart sequential identity assignment."""
        self.items = []
        self.next_id = 1

    def add(self, sector, kind, power, difficulty):
        """Create and index one contact."""
        alien = build_alien(self.next_id, sector, kind, power, difficulty)
        self.next_id += 1
        self.items.append(alien)
        return alien

    def find(self, ident):
        """Look up a contact without linear searching the aggregate views."""
        for alien in self.items:
            if alien.ident == ident:
                return alien
        return None

    def active(self):
        """Return the mutable active subset in insertion order."""
        return [alien for alien in self.items if alien.status == "active"]

    def active_power(self):
        """Sum power for the active defence calculation."""
        total = 0
        for alien in self.active():
            total += alien.power
        return total

    def sector_counts(self):
        """Count active contacts per sector for report rendering."""
        counts = {}
        for alien in self.active():
            counts[alien.sector] = counts.get(alien.sector, 0) + 1
        return counts
