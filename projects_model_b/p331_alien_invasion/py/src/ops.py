"""Stateful operations, combat policy and journal-backed mutations."""
from dataclasses import dataclass, field
from domain import resolve_damage
from journal import JournalLog
from registry import Registry


@dataclass
class GameState:
    """All data restored by a rollback frame."""
    base: str = ""
    difficulty: int = 0
    revision: int = 0
    score: int = 0
    initialized: bool = False
    registry: Registry = field(default_factory=Registry)


class OperationEngine:
    """Coordinates scenario state, combat and rollback policy."""
    def __init__(self):
        self.state = GameState()
        self.journal = JournalLog()

    def initialize(self, base, difficulty):
        """Reset the timeline and install a new defence scenario."""
        self.state = GameState(base, difficulty, 0, 0, True, Registry())
        self.journal.clear()
        return {"ok": True, "base": base, "difficulty": difficulty, "revision": 0}

    def deploy(self, sector, kind, power):
        """Add one contact as a journaled mutation."""
        self.journal.record(self.state)
        self.state.revision += 1
        alien = self.state.registry.add(sector, kind, power, self.state.difficulty)
        return {"ok": True, "alien": alien, "revision": self.state.revision}

    def strike(self, ident, weapon):
        """Apply integer damage, awarding score exactly once on a kill."""
        alien = self.state.registry.find(ident)
        if alien is None:
            return {"ok": False, "error": "ERR NOT_FOUND id=" + str(ident)}
        if alien.status != "active":
            return {"ok": False, "error": "ERR ALREADY_DOWN id=" + str(ident)}
        self.journal.record(self.state)
        self.state.revision += 1
        damage = resolve_damage(alien.kind, weapon, self.state.difficulty)
        alien.hp = max(0, alien.hp - damage)
        gain = 0
        if alien.hp == 0:
            alien.status = "down"
            gain = alien.reward
            self.state.score += gain
        return {"ok": True, "alien": alien, "damage": damage, "gain": gain,
                "total": self.state.score, "revision": self.state.revision}

    def rollback(self, steps):
        """Restore a prior frame and report the resulting active count."""
        if steps > self.journal.available():
            return {"ok": False, "error": "ERR BAD_ROLLBACK steps=" + str(steps)
                    + " available=" + str(self.journal.available())}
        restored = self.journal.rollback(steps)
        if restored is None:
            return {"ok": False, "error": "ERR BAD_ROLLBACK steps=" + str(steps)}
        self.state = restored
        return {"ok": True, "revision": self.state.revision,
                "active": len(self.state.registry.active()),
                "total": len(self.state.registry.items), "score": self.state.score}
