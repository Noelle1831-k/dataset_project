"""Stateful tactical mutations, guards, and score accounting."""

from domain import (damage_for, manhattan, new_unit, opposite, valid_kind,
                    valid_side, within_grid)
from lexer import is_identifier


def only_keys(parsed, allowed):
    """Reject undeclared keys so typos cannot be silently ignored."""
    if any(key not in allowed for key in parsed.args):
        return "SYNTAX"
    return None


def decode_int(parsed, key, default=None, low=None, high=None):
    return parsed.integer(key, default=default, low=low, high=high)


class OperationEngine:
    """Applies validated commands and journals every successful mutation."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def handle(self, parsed):
        method = {
            "INIT": self._init,
            "DEPLOY": self._deploy,
            "MOVE": self._move,
            "STRIKE": self._strike,
            "ROLLBACK": self._rollback,
        }.get(parsed.command)
        if method is None:
            return None, "SYNTAX"
        return method(parsed)

    def _init(self, parsed):
        if only_keys(parsed, {"width", "height"}):
            return None, "SYNTAX"
        width, err = decode_int(parsed, "width", low=1, high=200)
        if err:
            return None, err
        height, err = decode_int(parsed, "height", low=1, high=200)
        if err:
            return None, err
        if self.registry.initialized:
            return None, "STATE"
        self.registry.initialize(width, height)
        self.journal.reset()
        return f"OK INIT width={width} height={height}", None

    def _deploy(self, parsed):
        needed = {"id", "side", "kind", "x", "y", "hp", "atk", "range"}
        if only_keys(parsed, needed):
            return None, "SYNTAX"
        if not self.registry.initialized:
            return None, "STATE"
        missing = [key for key in needed if not parsed.has(key)]
        if missing:
            return None, "SYNTAX"
        uid = parsed.value("id")
        if not is_identifier(uid):
            return None, "ARG"
        side = parsed.value("side")
        kind = parsed.value("kind")
        if not valid_side(side) or not valid_kind(kind):
            return None, "ARG"
        x, err = decode_int(parsed, "x")
        if err:
            return None, err
        y, err = decode_int(parsed, "y")
        if err:
            return None, err
        hp, err = decode_int(parsed, "hp", low=1, high=999)
        if err:
            return None, err
        atk, err = decode_int(parsed, "atk", low=1, high=999)
        if err:
            return None, err
        unit_range, err = decode_int(parsed, "range", low=1, high=20)
        if err:
            return None, err
        if uid in self.registry.units:
            return None, "DUP"
        if self.registry.full():
            return None, "FULL"
        if not within_grid(self.registry.width, self.registry.height, x, y):
            return None, "BOUNDS"
        if self.registry.occupant_at(x, y) is not None:
            return None, "OCCUPIED"
        unit = new_unit(uid, side, kind, x, y, hp, atk, unit_range)
        if unit is None:
            return None, "ARG"
        self.journal.record(self.registry)
        self.registry.add(unit)
        return f"OK DEPLOY id={uid}", None

    def _move(self, parsed):
        if only_keys(parsed, {"id", "x", "y"}):
            return None, "SYNTAX"
        if not self.registry.initialized:
            return None, "STATE"
        if not parsed.has("id"):
            return None, "SYNTAX"
        unit = self.registry.get(parsed.value("id"))
        if unit is None:
            return None, "NOT_FOUND"
        x, err = decode_int(parsed, "x")
        if err:
            return None, err
        y, err = decode_int(parsed, "y")
        if err:
            return None, err
        if not unit.active:
            return None, "ARG"
        if not within_grid(self.registry.width, self.registry.height, x, y):
            return None, "BOUNDS"
        distance = manhattan(unit.x, unit.y, x, y)
        if distance > unit.move_limit:
            return None, "ARG"
        if self.registry.occupant_at(x, y, exclude=unit.uid) is not None:
            return None, "OCCUPIED"
        self.journal.record(self.registry)
        unit.x, unit.y = x, y
        return f"OK MOVE id={unit.uid} x={x} y={y}", None

    def _strike(self, parsed):
        if only_keys(parsed, {"id", "target"}):
            return None, "SYNTAX"
        if not self.registry.initialized:
            return None, "STATE"
        if not parsed.has("id") or not parsed.has("target"):
            return None, "SYNTAX"
        attacker = self.registry.get(parsed.value("id"))
        target = self.registry.get(parsed.value("target"))
        if attacker is None or target is None:
            return None, "NOT_FOUND"
        if not attacker.active or not target.active:
            return None, "ARG"
        if attacker.side == target.side:
            return None, "ARG"
        distance = manhattan(attacker.x, attacker.y, target.x, target.y)
        if distance > attacker.range:
            return None, "ARG"
        damage = damage_for(attacker, distance)
        self.journal.record(self.registry)
        applied = min(damage, target.hp)
        target.hp -= applied
        totals = self.registry.totals[attacker.side]
        totals["damage"] += applied
        totals["score"] += applied
        killed = target.hp == 0
        if killed:
            target.status = "dead"
            totals["kills"] += 1
            totals["score"] += 25
        line = (f"OK STRIKE {attacker.uid} {target.uid} dmg={damage} "
                f"hp={target.hp} status={target.status}")
        return line, None

    def _rollback(self, parsed):
        if only_keys(parsed, {"steps"}):
            return None, "SYNTAX"
        if not self.registry.initialized:
            return None, "STATE"
        steps, err = decode_int(parsed, "steps", default=1, low=1, high=100)
        if err:
            return None, err
        if not self.journal.rollback(self.registry, steps):
            return None, "EMPTY"
        return f"OK ROLLBACK steps={steps}", None
