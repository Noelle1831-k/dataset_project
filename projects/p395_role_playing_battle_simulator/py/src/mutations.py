"""Create, edit, delete, and deterministic round-resolution transitions."""

from parser import ParseError, parse_add, parse_update, parse_int, is_id
from store import Character, MAX_CHARS
from history import record


def add(battle, history, args):
    ident, team, hp, atk, deff, spd = parse_add(args)
    if battle.find(ident) >= 0:
        raise ParseError("ERR_DUP_ID")
    if len(battle.chars) >= MAX_CHARS:
        raise ParseError("ERR_FULL")
    record(history, battle, "ADD")
    battle.insert(Character(ident, team, hp, atk, deff, spd))
    return "OK ADD " + ident


def update(battle, history, args):
    ident, field, value = parse_update(args)
    index = battle.find(ident)
    if index < 0:
        raise ParseError("ERR_NOT_FOUND")
    record(history, battle, "UPDATE")
    unit = battle.chars[index]
    if field == "hp":
        unit.hp = value
    elif field == "atk":
        unit.atk = value
    elif field == "def":
        unit.deff = value
    elif field == "spd":
        unit.spd = value
    else:
        unit.team = value
    return "OK UPDATE %s %s %s" % (ident, field, value)


def delete(battle, history, args):
    if len(args) != 1:
        raise ParseError("ERR_ARG_COUNT")
    ident = args[0]
    if not is_id(ident):
        raise ParseError("ERR_ID")
    index = battle.find(ident)
    if index < 0:
        raise ParseError("ERR_NOT_FOUND")
    record(history, battle, "DELETE")
    battle.remove_at(index)
    return "OK DELETE " + ident


def step(battle, history, args):
    if args:
        raise ParseError("ERR_ARG_COUNT")
    if not battle.living("A") or not battle.living("B"):
        raise ParseError("ERR_BATTLE")
    record(history, battle, "STEP")
    actors = sorted(battle.living(), key=lambda unit: (-unit.spd, unit.ident))
    hits = 0
    knockouts = 0
    for actor in actors:
        if actor.hp <= 0:
            continue
        targets = [unit for unit in battle.chars
                   if unit.hp > 0 and unit.team != actor.team]
        if not targets:
            break
        target = min(targets, key=lambda unit: (-unit.spd, unit.hp, unit.ident))
        damage = actor.atk - target.deff // 2
        if damage < 1:
            damage = 1
        target.hp -= damage
        if target.hp < 0:
            target.hp = 0
        hits += 1
        if target.hp == 0:
            knockouts += 1
    battle.turn += 1
    return "OK STEP %d %d %d" % (battle.turn, hits, knockouts)
