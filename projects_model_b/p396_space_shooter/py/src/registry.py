"""Indexed entity repository and aggregate counters for a game run."""

import copy
from domain import ACTIVE, DESTROYED


class Registry:
    """Owns the mutable simulation state and exposes indexed lookups."""

    def __init__(self):
        self.ship = None
        self.enemies = {}
        self.spawned = 0
        self.initialized = False

    def reset(self, ship):
        """Install a fresh ship and clear all entities and counters."""
        self.ship = ship
        self.enemies = {}
        self.spawned = 0
        self.initialized = True

    def register(self, enemy):
        """Insert a new enemy, rejecting identifiers already seen in the run."""
        if enemy.ident in self.enemies:
            return False
        self.enemies[enemy.ident] = enemy
        self.spawned += 1
        return True

    def lookup(self, ident):
        """Resolve an enemy id or return None without raising."""
        return self.enemies.get(ident)

    def active_enemies(self):
        """Return every living enemy in canonical id order."""
        return [e for e in self.ordered() if e.status == ACTIVE]

    def ordered(self):
        """Return entities sorted by their unique identifier."""
        return [self.enemies[key] for key in sorted(self.enemies)]

    def counters(self):
        """Aggregate lifecycle totals from the indexed repository."""
        active = 0
        for enemy in self.enemies.values():
            if enemy.status == ACTIVE:
                active += 1
        return active, self.spawned - active

    def snapshot(self):
        """Capture a detached deep copy suitable for journal rollback."""
        return copy.deepcopy({
            "ship": self.ship,
            "enemies": self.enemies,
            "spawned": self.spawned,
            "initialized": self.initialized,
        })

    def restore(self, snap):
        """Replace current state with a previously captured snapshot."""
        self.ship = snap["ship"]
        self.enemies = snap["enemies"]
        self.spawned = snap["spawned"]
        self.initialized = snap["initialized"]
