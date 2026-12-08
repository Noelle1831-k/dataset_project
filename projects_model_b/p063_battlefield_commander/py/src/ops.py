"""Stateful battlefield operations, policies and engagement resolution."""

from typing import Any, Dict, Optional, Tuple

from domain import (STANCE_FACTOR, TERRAIN_FACTOR, GameState, build_squad, clamp)
from journal import JournalLog
from registry import Registry

Result = Tuple[bool, str, Dict[str, Any]]


class OperationEngine:
    """Coordinates the world, roster and journal behind command policy."""

    def __init__(self, state: GameState, registry: Registry, journal: JournalLog) -> None:
        self.state = state
        self.registry = registry
        self.journal = journal

    def _record(self, kind: str) -> None:
        self.journal.record(kind, self.state.to_dict(), self.registry.snapshot())

    def initialize(self, terrain: str, supplies: int, morale: int) -> Result:
        """Reset all mutable state and clear undo history."""
        self.state.reset(terrain, supplies, morale)
        self.registry.clear()
        self.journal.clear()
        return True, "", {"terrain": terrain, "supplies": supplies, "morale": morale}

    def register(self, sid: str, unit: str, strength: int, sector: int, stance: str) -> Result:
        """Create a squad while preserving duplicate and journal invariants."""
        if self.registry.get(sid) is not None:
            return False, "DUPLICATE", {}
        self._record("REGISTER")
        self.registry.add(build_squad(sid, unit, strength, sector, stance))
        return True, "", {"id": sid, "type": unit, "strength": strength,
                          "sector": sector, "stance": stance, "total": self.registry.total()}

    def update(self, sid: str, changes: Dict[str, Any]) -> Result:
        """Apply optional field changes to an existing squad."""
        squad = self.registry.get(sid)
        if squad is None:
            return False, "NOT_FOUND", {}
        self._record("UPDATE")
        if "strength" in changes:
            squad.strength = changes["strength"]
        if "sector" in changes:
            squad.sector = changes["sector"]
        if "stance" in changes:
            squad.stance = changes["stance"]
        return True, "", {"id": squad.sid, "strength": squad.strength,
                          "sector": squad.sector, "stance": squad.stance,
                          "total": self.registry.total()}

    def engage(self, sector: int, enemy: int) -> Result:
        """Resolve one deterministic sector battle and apply its consequences."""
        engaged = self.registry.in_sector(sector)
        if not engaged:
            return False, "EMPTY", {}
        cost = len(engaged) * 5 + enemy // 100
        if cost > self.state.supplies:
            return False, "SUPPLIES", {}
        self._record("ENGAGE")
        stance_sum = sum(s.strength * STANCE_FACTOR[s.stance] for s in engaged)
        force = stance_sum * TERRAIN_FACTOR[self.state.terrain] // 100000000
        force += self.state.morale * 3 + self.state.supplies // 20
        power = enemy * 10
        if force > power:
            result = "victory"
            rate = 1500 + power * 4000 // max(force, 1)
        elif force < power:
            result = "defeat"
            rate = 5000 + force * 3000 // power
        else:
            result = "draw"
            rate = 2500
        casualties = 0
        routed = 0
        for squad in engaged:
            loss = squad.strength * rate // 10000
            if squad.strength > 0 and loss == 0:
                loss = 1
            loss = min(loss, squad.strength)
            squad.strength -= loss
            casualties += loss
            if squad.strength == 0:
                routed += 1
            squad.battles += 1
            if result == "victory":
                squad.wins += 1
            elif result == "defeat":
                squad.losses += 1
        self.state.supplies -= cost
        self.state.battles += 1
        if result == "victory":
            self.state.wins += 1
            self.state.morale = clamp(self.state.morale + 4, 0, 100)
        elif result == "defeat":
            self.state.losses += 1
            self.state.morale = clamp(self.state.morale - 6, 0, 100)
        return True, "", {"sector": sector, "enemy": enemy, "result": result,
                          "force": force, "enemy_power": power, "casualties": casualties,
                          "routed": routed, "supplies": self.state.supplies,
                          "morale": self.state.morale, "battles": self.state.battles}

    def rollback(self, steps: int) -> Result:
        """Replay one journal snapshot and discard newer history."""
        snapshot = self.journal.replay(steps)
        if snapshot is None:
            return False, "RANGE", {}
        for key, value in snapshot.state.items():
            setattr(self.state, key, value)
        self.registry.restore(snapshot.squads)
        return True, "", {"steps": steps, "depth": self.journal.depth(),
                          "total": self.registry.total(), "supplies": self.state.supplies,
                          "morale": self.state.morale}
