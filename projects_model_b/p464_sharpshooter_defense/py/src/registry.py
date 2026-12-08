"""Indexed repository for defenders, intruders and battle-level counters."""
import copy


class Registry:
    """Owns all mutable world state and provides O(1) identifier lookup."""

    def __init__(self):
        self.reset(0, 0)

    def reset(self, base_hp, max_ticks):
        """Install a fresh scenario and discard all indexed entities."""
        self.inited = base_hp > 0
        self.base_hp = base_hp
        self.max_ticks = max_ticks
        self.ticks = 0
        self.snipers = {}
        self.enemies = {}
        self.eliminated = 0
        self.breached = 0

    def has_id(self, ident):
        """Check both indexes so identifiers stay globally unique."""
        return ident in self.snipers or ident in self.enemies

    def add_sniper(self, sniper):
        """Insert a defender into the primary index."""
        self.snipers[sniper.ident] = sniper

    def add_enemy(self, enemy):
        """Insert an intruder into the primary index."""
        self.enemies[enemy.ident] = enemy

    def sniper(self, ident):
        """Look up a defender by identifier."""
        return self.snipers.get(ident)

    def enemy(self, ident):
        """Look up an intruder by identifier."""
        return self.enemies.get(ident)

    def active_enemies(self):
        """Return live intruders in insertion order."""
        return [enemy for enemy in self.enemies.values() if enemy.active]

    def snapshot(self):
        """Capture a deep, detached copy suitable for journal replay."""
        return {
            "inited": self.inited,
            "base_hp": self.base_hp,
            "max_ticks": self.max_ticks,
            "ticks": self.ticks,
            "snipers": copy.deepcopy(self.snipers),
            "enemies": copy.deepcopy(self.enemies),
            "eliminated": self.eliminated,
            "breached": self.breached,
        }

    def restore(self, snap):
        """Restore an earlier journal snapshot into this registry."""
        self.inited = snap["inited"]
        self.base_hp = snap["base_hp"]
        self.max_ticks = snap["max_ticks"]
        self.ticks = snap["ticks"]
        self.snipers = copy.deepcopy(snap["snipers"])
        self.enemies = copy.deepcopy(snap["enemies"])
        self.eliminated = snap["eliminated"]
        self.breached = snap["breached"]
