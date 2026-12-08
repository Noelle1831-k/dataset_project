"""Stateful squad operations, drill policy, and rollback orchestration."""
from domain import adjusted_power, build_unit
from journal import JournalLog
from lexer import (
    LexError,
    decode_id,
    decode_int,
    decode_role,
    decode_text,
    require_keys,
)
from registry import make_registry

BATTLE_ZERO = {"wins": 0, "losses": 0, "total_score": 0, "best_score": 0, "last_wave": 0}


class OperationEngine:
    """Owns registry mutations, battle totals, and snapshot history."""

    def __init__(self):
        self.registry = make_registry()
        self.battle = dict(BATTLE_ZERO)
        self.journal = JournalLog(self.registry.units, self.battle)
        self.tick = 0

    def _commit(self):
        self.journal.commit(self.registry.units, self.battle)
        self.tick += 1

    def recruit(self, fields):
        """Validate and enlist a fresh roster member."""
        require_keys(fields, ("id", "name", "role", "power", "stamina", "cost"))
        uid = decode_id(fields)
        name = decode_text(fields, "name", 24)
        role = decode_role(fields)
        power = decode_int(fields, "power", 0, 999)
        stamina = decode_int(fields, "stamina", 0, 999)
        cost = decode_int(fields, "cost", 1, 99)
        if self.registry.find(uid) is not None:
            raise LexError("DUPLICATE")
        unit = build_unit(uid, name, role, power, stamina, cost)
        if not self.registry.add(unit):
            raise LexError("FULL")
        self._commit()
        return [f"OK RECRUIT {uid} units={self.registry.count()}"]

    def update(self, fields):
        """Change mutable stats while preserving name and role."""
        require_keys(fields, ("id", "power", "stamina", "cost"))
        uid = decode_id(fields)
        power = decode_int(fields, "power", 0, 999, required=False, default=None)
        stamina = decode_int(fields, "stamina", 0, 999, required=False, default=None)
        cost = decode_int(fields, "cost", 1, 99, required=False, default=None)
        if power is None and stamina is None and cost is None:
            raise LexError("MISSING")
        changed = self.registry.update(uid, power, stamina, cost)
        if changed is None:
            raise LexError("NOT_FOUND")
        self._commit()
        return [
            f"OK UPDATE {uid} power={changed.power} "
            f"stamina={changed.stamina} cost={changed.cost}"
        ]

    def remove(self, fields):
        """Dismiss a unit and record the inverse-capable state."""
        require_keys(fields, ("id",))
        uid = decode_id(fields)
        removed = self.registry.remove(uid)
        if removed is None:
            raise LexError("NOT_FOUND")
        self._commit()
        return [f"OK REMOVE {uid} units={self.registry.count()}"]

    def drill(self, fields):
        """Run one exact-integer deterministic skirmish."""
        require_keys(fields, ("wave",))
        wave = decode_int(fields, "wave", 1, 20, required=False, default=1)
        active_units = [unit for unit in self.registry.units if unit.active == 1]
        if not active_units:
            raise LexError("EMPTY")
        attack = sum(adjusted_power(unit) for unit in active_units)
        attack += 7 * len(active_units) + wave * 3
        defense = sum(unit.stamina for unit in active_units) + 5 * len(active_units)
        enemy_attack = 50 + wave * 17
        enemy_defense = 70 + wave * 12
        team_edge = attack + defense // 2
        enemy_edge = enemy_attack + enemy_defense // 2
        margin = team_edge - enemy_edge
        won = team_edge >= enemy_edge
        if won:
            score = 500 + margin * 3 + len(active_units) * 10
            self.battle["wins"] += 1
        else:
            score = max(0, 200 + margin * 2)
            self.battle["losses"] += 1
        self.battle["total_score"] += score
        if score > self.battle["best_score"]:
            self.battle["best_score"] = score
        self.battle["last_wave"] = wave
        self._commit()
        result = "WIN" if won else "LOSS"
        return [
            f"OK DRILL result={result} wave={wave} score={score} "
            f"attack={attack} defense={defense} enemy={enemy_edge} "
            f"wins={self.battle['wins']} losses={self.battle['losses']}"
        ]

    def rollback(self, fields):
        """Restore history and report the recovered aggregate state."""
        require_keys(fields, ("steps",))
        steps = decode_int(fields, "steps", 1, 16, required=False, default=1)
        restored = self.journal.rollback(steps)
        if restored is None:
            raise LexError("HISTORY")
        self.registry.units = restored["units"]
        self.battle = restored["battle"]
        self.tick += 1
        return [
            f"OK ROLLBACK steps={steps} units={self.registry.count()} "
            f"wins={self.battle['wins']} losses={self.battle['losses']}"
        ]
