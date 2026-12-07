"""Stateful mutations and policy rules for encyclopedia records."""
from domain import Monster, field_value
from lexer import LexError, decode_int, require

REGISTER_KEYS = ("id", "name", "element", "hp", "atk", "def", "reward")
UPDATE_KEYS = ("id", "field", "value")


def register(reg, pairs):
    """Create a validated monster, rejecting duplicates and extra keys."""
    if set(pairs) != set(REGISTER_KEYS):
        raise LexError("register shape")
    raw = require(pairs, REGISTER_KEYS)
    mid = decode_int(raw[0])
    if mid < 1 or mid > 9999:
        raise LexError("id range")
    name = field_value("name", raw[1])
    element = field_value("element", raw[2])
    hp = field_value("hp", raw[3])
    atk = field_value("atk", raw[4])
    defense = field_value("def", raw[5])
    reward = field_value("reward", raw[6])
    monster = Monster(mid, name, element, hp, atk, defense, reward)
    if not reg.add(monster):
        return ["ERR DUP id=%d" % mid]
    return ["OK REGISTER id=%d total=%d" % (mid, len(reg.monsters))]


def update(reg, pairs):
    """Update one mutable field while preserving the record identity."""
    if set(pairs) != set(UPDATE_KEYS):
        raise LexError("update shape")
    raw = require(pairs, UPDATE_KEYS)
    mid = decode_int(raw[0])
    if mid < 1 or mid > 9999:
        raise LexError("id range")
    monster = reg.get(mid)
    if monster is None:
        return ["ERR NOT_FOUND id=%d" % mid]
    field, value = raw[1], field_value(raw[1], raw[2])
    setattr(monster, "defense" if field == "def" else field, value)
    return ["OK UPDATE id=%d field=%s value=%s" % (mid, field, value)]


def defeat(reg, pairs):
    """Award a monster's reward once and flip its defeated state."""
    if set(pairs) != {"id"}:
        raise LexError("defeat shape")
    mid = decode_int(pairs["id"])
    if mid < 1 or mid > 9999:
        raise LexError("id range")
    monster = reg.get(mid)
    if monster is None:
        return ["ERR NOT_FOUND id=%d" % mid]
    if monster.defeated:
        return ["ERR DUP_DEFEAT id=%d" % mid]
    monster.defeated = 1
    reg.reward_total += monster.reward
    return ["OK DEFEAT id=%d reward=%d defeated=1" % (mid, monster.reward)]
