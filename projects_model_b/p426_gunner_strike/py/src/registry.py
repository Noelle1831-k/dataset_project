"""Indexed enemy repository and aggregate counters."""
from domain import Enemy


class EnemyRegistry:
    """Stores enemies by id and exposes aggregate views."""

    def __init__(self, enemies=None):
        self.enemies = list(enemies or [])
        self.by_id = {enemy.eid: enemy for enemy in self.enemies}

    def replace(self, enemies):
        """Replace the roster and rebuild the id index."""
        self.enemies = list(enemies)
        self.by_id = {enemy.eid: enemy for enemy in self.enemies}

    def get(self, eid):
        """Look up an enemy id, returning None when absent."""
        return self.by_id.get(eid)

    def alive(self):
        """Return living enemies in stable id order."""
        return [enemy for enemy in self.enemies if enemy.status == "alive"]

    def dead(self):
        """Return defeated enemies in stable id order."""
        return [enemy for enemy in self.enemies if enemy.status == "dead"]

    def count(self, status=None):
        """Count the roster, optionally by status."""
        if status is None:
            return len(self.enemies)
        return sum(1 for enemy in self.enemies if enemy.status == status)

    def hp_total(self):
        """Sum current hit points across the roster."""
        total = 0
        for enemy in self.enemies:
            total += enemy.hp
        return total

    def alive_kind(self, kind):
        """Count living enemies of a specific kind."""
        total = 0
        for enemy in self.enemies:
            if enemy.status == "alive" and enemy.kind == kind:
                total += 1
        return total
