"""Indexed monster repository and aggregate counters."""
from domain import Monster


class Registry:
    """Primary store; records are keyed by integer id."""

    def __init__(self):
        self.monsters = {}
        self.reward_total = 0

    def add(self, monster):
        """Insert a unique record and report whether it was accepted."""
        if monster.id in self.monsters:
            return False
        self.monsters[monster.id] = monster
        return True

    def get(self, monster_id):
        """Look up a record without raising KeyError."""
        return self.monsters.get(monster_id)

    def defeated_count(self):
        """Count defeated entries for reports."""
        return sum(1 for monster in self.monsters.values() if monster.defeated)

    def snapshot(self):
        """Capture a value-only copy suitable for journal replay."""
        return tuple((m.id, m.name, m.element, m.hp, m.atk, m.defense,
                      m.reward, m.defeated)
                     for m in sorted(self.monsters.values(), key=lambda m: m.id))

    def restore(self, snapshot):
        """Replace all records and rebuild denormalized counters."""
        self.monsters = {}
        for row in snapshot:
            monster = Monster(*row)
            self.monsters[monster.id] = monster
        self.reward_total = sum(m.reward for m in self.monsters.values()
                                if m.defeated)
