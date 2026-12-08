"""Stateful military operations, policy rules and engagement resolution."""

from domain import (DEPLOYED, DESTROYED, MOVE_COST, apply_damage, build_unit,
                    is_live)
from lexer import decode_front, decode_id, decode_kind, decode_uint


class OpError(Exception):
    """Domain-level rejection carrying a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _require(tokens, count):
    if len(tokens) != count:
        raise OpError("SYNTAX")


def apply_register(reg, journal, tokens):
    """Create a reserve unit and journal the prior registry state."""
    _require(tokens, 4)
    uid = decode_id(tokens[0])
    kind = decode_kind(tokens[1])
    strength = decode_uint(tokens[2], 0, 10000)
    supply = decode_uint(tokens[3], 0, 10000)
    if reg.get(uid) is not None:
        raise OpError("DUP_ID")
    journal.record(reg)
    unit = build_unit(uid, kind, strength, supply)
    if not reg.add(unit):
        raise OpError("CAPACITY")
    return ["OK REGISTER %s %d" % (uid, unit.power())]


def apply_mobilize(reg, journal, tokens):
    """Deploy a unit to a front, charging its movement supply cost."""
    _require(tokens, 2)
    uid = decode_id(tokens[0])
    front = decode_front(tokens[1])
    unit = reg.get(uid)
    if unit is None:
        raise OpError("NOT_FOUND")
    if unit.status == DESTROYED:
        raise OpError("DESTROYED")
    cost = MOVE_COST[unit.kind]
    if unit.supply < cost:
        raise OpError("SUPPLY_LOW")
    journal.record(reg)
    unit.supply -= cost
    unit.front = front
    unit.status = DEPLOYED
    return ["OK MOBILIZE %s %s %d" % (uid, front, unit.supply)]


def _front_units(reg, front):
    return [u for u in reg.ordered()
            if u.front == front and u.status == DEPLOYED and is_live(u)]


def apply_engage(reg, journal, tokens):
    """Resolve an integer engagement on one front and apply damage."""
    _require(tokens, 2)
    front = decode_front(tokens[0])
    intensity = decode_uint(tokens[1], 1, 500)
    targets = _front_units(reg, front)
    if not targets:
        raise OpError("EMPTY_FRONT")
    attack = sum(unit.power() for unit in targets)
    defense = intensity * 100
    victory = attack >= defense
    damage = intensity // 3 if victory else intensity // 2 + 1
    drain = intensity // 4 + 1
    journal.record(reg)
    for unit in targets:
        was_live = is_live(unit)
        apply_damage(unit, damage, drain)
        if was_live and unit.status == DESTROYED:
            reg.note_destroyed()
    verdict = "WIN" if victory else "LOSS"
    return ["OK ENGAGE %s %s %d %d %d"
            % (front, verdict, attack, defense, damage)]
