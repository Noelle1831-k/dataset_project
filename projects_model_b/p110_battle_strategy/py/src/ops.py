"""Stateful battle operations: deploy, maneuver, strike and tick advance."""

from domain import (MAX_UNITS, MAX_ZONES, MORALE_MAX, STR_MAX, MOVE_MORALE_FLOOR,
                    ADVANCE_LOW_STR, COUNTER_DIVISOR, build_unit, clamp,
                    matchup_multiplier)
from lexer import LexError, decode_int, parse_pairs

DEPLOY_KEYS = ("side", "cls", "str", "morale", "zone")


def _require(fields, key):
    if key not in fields:
        raise LexError("SYNTAX")
    return fields[key]


def _gap(left, right):
    """Absolute zone distance."""
    delta = left - right
    return -delta if delta < 0 else delta


class OperationEngine:
    """Applies validated commands to the registry and its journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _ready(self):
        if not self.registry.initialized():
            raise LexError("STATE")

    def initialize(self, args):
        fields = parse_pairs(args, ("zones",))
        zones = decode_int(_require(fields, "zones"), 1, MAX_ZONES)
        self.registry.reset(zones)
        self.journal.clear()
        return ["OK INIT zones=%d tick=0" % zones]

    def deploy(self, args):
        self._ready()
        fields = parse_pairs(args, DEPLOY_KEYS)
        unit = build_unit(self.registry.next_seq, fields)
        if unit.zone > self.registry.zones:
            raise LexError("RANGE")
        if self.registry.size() >= MAX_UNITS:
            raise LexError("LIMIT")
        self.journal.record(self.registry.snapshot())
        self.registry.append(unit)
        return ["OK DEPLOY id=%s side=%s cls=%s str=%d morale=%d zone=%d tick=%d"
                % (unit.uid, unit.side, unit.cls, unit.str, unit.morale,
                   unit.zone, self.registry.tick)]

    def move(self, args):
        self._ready()
        fields = parse_pairs(args, ("id", "zone"))
        target = decode_int(_require(fields, "zone"), 1, self.registry.zones)
        unit = self.registry.require(_require(fields, "id"))
        cost = _gap(unit.zone, target) * 2
        if unit.morale < cost:
            raise LexError("MORALE")
        self.journal.record(self.registry.snapshot())
        origin = unit.zone
        unit.zone = target
        unit.morale = clamp(unit.morale - cost, 0, MORALE_MAX)
        return ["OK MOVE id=%s from=%d zone=%d cost=%d morale=%d"
                % (unit.uid, origin, target, cost, unit.morale)]

    def strike(self, args):
        self._ready()
        fields = parse_pairs(args, ("atk", "def"))
        attacker = self.registry.require(_require(fields, "atk"))
        defender = self.registry.require(_require(fields, "def"))
        if attacker.side == defender.side:
            raise LexError("SIDE")
        if _gap(attacker.zone, defender.zone) > 1:
            raise LexError("RANGE")
        if attacker.morale < MOVE_MORALE_FLOOR:
            raise LexError("MORALE")
        self.journal.record(self.registry.snapshot())
        multiplier = matchup_multiplier(attacker.cls, defender.cls)
        damage = (attacker.str * multiplier) // 100 + attacker.morale // 10
        counter = damage // COUNTER_DIVISOR
        defender.str = clamp(defender.str - damage, 0, STR_MAX)
        attacker.str = clamp(attacker.str - counter, 0, STR_MAX)
        defender.morale = clamp(defender.morale - 8, 0, MORALE_MAX)
        if damage >= 25:
            attacker.morale = clamp(attacker.morale + 3, 0, MORALE_MAX)
        else:
            attacker.morale = clamp(attacker.morale - 3, 0, MORALE_MAX)
        killed = 0
        if defender.str == 0:
            defender.active = False
            killed += 1
        if attacker.str == 0:
            attacker.active = False
            killed += 1
        return ["OK STRIKE atk=%s def=%s dmg=%d ctr=%d dstr=%d astr=%d killed=%d"
                % (attacker.uid, defender.uid, damage, counter, defender.str,
                   attacker.str, killed)]

    def advance(self, args):
        self._ready()
        if args:
            raise LexError("SYNTAX")
        self.journal.record(self.registry.snapshot())
        self.registry.tick += 1
        for unit in self.registry.units:
            if not unit.active:
                continue
            if unit.str < ADVANCE_LOW_STR:
                unit.morale = clamp(unit.morale - 1, 0, MORALE_MAX)
            else:
                unit.morale = clamp(unit.morale + 2, 0, MORALE_MAX)
        return ["OK ADVANCE tick=%d active=%d"
                % (self.registry.tick, self.registry.active_count())]

    def undo(self, args):
        self._ready()
        if args:
            raise LexError("SYNTAX")
        snapshot = self.journal.pop()
        if snapshot is None:
            raise LexError("EMPTY")
        self.registry.restore(snapshot)
        return ["OK UNDO revision=%d tick=%d"
                % (self.journal.depth(), self.registry.tick)]
