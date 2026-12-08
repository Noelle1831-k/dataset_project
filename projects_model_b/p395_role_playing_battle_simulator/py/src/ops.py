"""Stateful battle operations, policy gates, and snapshot rollback."""
from domain import SKILLS, SIDES, ROLES, MAX_ENERGY, make_unit, effective_power
from domain import apply_damage, apply_heal, role_bonus
from registry import Registry
from journal import JournalLog
from lexer import InputError


class BattleEngine:
    """Owns the registry, tick clock, and reversible command operations."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.ready = False
        self.team_a = "BLUE"
        self.team_b = "RED"
        self.tick = 0

    def init(self, team_a, team_b):
        """Reset battle state, units, and rollback history."""
        self.registry.clear()
        self.journal.clear()
        self.ready = True
        self.team_a = team_a
        self.team_b = team_b
        self.tick = 0
        return f"OK INIT a={team_a} b={team_b} tick=0"

    def register(self, uid, side, role, hp, atk, defense, spd):
        """Validate and insert a participant before or during battle."""
        if not self.ready:
            raise InputError("STATE")
        if not self.registry.add(make_unit(uid, side, role, hp, atk, defense, spd)):
            raise InputError("DUPLICATE")
        unit = self.registry.get(uid)
        return f"OK REGISTER id={uid} side={side} role={role} hp={unit.hp}"

    def act(self, actor_id, target_id, skill):
        """Resolve exactly one deterministic action tick."""
        if not self.ready:
            raise InputError("STATE")
        actor = self.registry.get(actor_id)
        target = self.registry.get(target_id)
        if actor is None or target is None:
            raise InputError("NOT_FOUND")
        if actor.down:
            raise InputError("POLICY")
        if skill == "guard":
            if actor_id != target_id:
                raise InputError("TARGET")
            damage = 0
            healed = 0
            actor.guard = 1
        elif skill == "heal":
            if target.down or target.side != actor.side:
                raise InputError("POLICY")
            damage = 0
            healed = apply_heal(target, max(1, actor.atk * (100 + role_bonus(actor)) // 100 * 140 // 100))
        else:
            if target.down:
                raise InputError("TARGET")
            if skill == "heavy" and actor.energy < 40:
                raise InputError("POLICY")
            damage = apply_damage(target, effective_power(actor, skill))
            healed = 0
        if skill == "heavy":
            actor.energy = max(0, actor.energy - 40)
        else:
            gain = {"strike": 20, "guard": 30, "heal": 25}[skill]
            actor.energy = min(MAX_ENERGY, actor.energy + gain)
        self.journal.record(self.tick, self.registry.snapshot())
        self.tick += 1
        self.registry._units[actor_id] = actor
        self.registry._units[target_id] = target
        return (f"OK ACT tick={self.tick} actor={actor_id} target={target_id} skill={skill} "
                f"damage={damage} heal={healed} hp={target.hp} status={target.label()} winner={self.winner()}")

    def undo(self):
        """Restore the state immediately before the latest successful action."""
        frame = self.journal.undo()
        if frame is None:
            raise InputError("EMPTY")
        self.tick, saved = frame
        self.registry.restore(saved)
        return f"OK UNDO tick={self.tick}"

    def winner(self):
        """Return NONE, A, B, or DRAW from living-side counts."""
        alive = self.registry.active_by_side()
        if alive["A"] and alive["B"]:
            return "NONE"
        if alive["A"]:
            return "A"
        if alive["B"]:
            return "B"
        return "DRAW"

    def status_line(self):
        """Render one summary line consumed by STATE."""
        living = self.registry.active_by_side()
        return (f"STATE tick={self.tick} units={self.registry.count()} "
                f"activeA={living['A']} activeB={living['B']} winner={self.winner()} "
                f"journal={self.journal.depth()}")

    def unit_lines(self):
        """Render one deterministic row per registered unit."""
        rows = []
        for unit in self.registry.units():
            rows.append(f"UNIT id={unit.uid} side={unit.side} role={unit.role} hp={unit.hp}/{unit.max_hp} "
                        f"energy={unit.energy} guard={unit.guard} status={unit.label()}")
        return rows
