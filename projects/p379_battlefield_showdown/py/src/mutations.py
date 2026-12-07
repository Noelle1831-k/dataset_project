"""State transitions: unit creation, single attacks and tick simulation."""

from parser import parse_ranged, parse_team, valid_id
from store import Unit

VETERAN_KILLS = 3
VETERAN_BONUS = 10
MAX_HP = 1000
MAX_ATK = 500
MAX_TICKS = 1000


def damage_of(unit):
    """Raw damage before the target's remaining hp clamps it."""
    if unit.kills >= VETERAN_KILLS:
        return unit.atk + VETERAN_BONUS
    return unit.atk


def pick_target(arena, attacker):
    """Lowest-hp living enemy, ties resolved by the lexicographically smaller id."""
    best = None
    for unit in arena.order:
        if not unit.is_alive():
            continue
        if unit.team == attacker.team:
            continue
        if best is None:
            best = unit
        elif unit.hp < best.hp:
            best = unit
        elif unit.hp == best.hp and unit.uid < best.uid:
            best = unit
    return best


def apply_attack(arena, attacker, target):
    """Resolve one strike; returns the applied damage and the target's hp left."""
    raw = damage_of(attacker)
    applied = raw
    if applied > target.hp:
        applied = target.hp
    target.hp = target.hp - applied
    arena.damage_total += applied
    if target.hp <= 0:
        target.hp = 0
        target.alive = False
        attacker.kills += 1
    return applied


def cmd_add(arena, history, tokens):
    if not arena.initialized:
        return ["ERR NO_STATE"]
    if len(tokens) != 5:
        return ["ERR SYNTAX"]
    uid = tokens[1]
    if not valid_id(uid):
        return ["ERR ARG"]
    team = parse_team(tokens[2])
    if team is None:
        return ["ERR ARG"]
    ok, hp = parse_ranged(tokens[3], 1, MAX_HP)
    if not ok:
        return ["ERR ARG"]
    ok, atk = parse_ranged(tokens[4], 1, MAX_ATK)
    if not ok:
        return ["ERR ARG"]
    if arena.find(uid) is not None:
        return ["ERR DUP_ID"]
    if arena.full():
        return ["ERR CAPACITY"]
    history.record(arena)
    arena.insert(Unit(uid, team, hp, atk))
    return ["OK ADD " + uid + " " + team + " " + str(hp) + " " + str(atk)]


def cmd_act(arena, history, tokens):
    if not arena.initialized:
        return ["ERR NO_STATE"]
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    attacker = arena.find(tokens[1])
    if attacker is None or not valid_id(tokens[1]):
        return ["ERR NO_UNIT"]
    if not valid_id(tokens[2]):
        return ["ERR NO_TARGET"]
    if tokens[1] == tokens[2]:
        return ["ERR SELF_TARGET"]
    target = arena.find(tokens[2])
    if target is None or not target.is_alive():
        return ["ERR NO_TARGET"]
    if not attacker.is_alive():
        return ["ERR DEAD_ATTACKER"]
    if attacker.team == target.team:
        return ["ERR FRIENDLY_FIRE"]
    history.record(arena)
    applied = apply_attack(arena, attacker, target)
    return ["OK ACT " + attacker.uid + " " + target.uid + " " + str(applied) + " "
            + str(target.hp) + " " + str(attacker.kills)]


def cmd_step(arena, history, tokens):
    if not arena.initialized:
        return ["ERR NO_STATE"]
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    ok, ticks = parse_ranged(tokens[1], 1, MAX_TICKS)
    if not ok:
        return ["ERR ARG"]
    history.record(arena)
    ran = 0
    eliminated = 0
    for _ in range(ticks):
        attackers = sorted([u for u in arena.order if u.is_alive()],
                           key=lambda u: u.uid)
        if not attackers:
            break
        if pick_target(arena, attackers[0]) is None:
            break
        ran += 1
        for attacker in attackers:
            if not attacker.is_alive():
                continue
            target = pick_target(arena, attacker)
            if target is None:
                break
            before_hp = target.hp
            apply_attack(arena, attacker, target)
            if target.hp == 0 and before_hp > 0:
                eliminated += 1
    return ["OK STEP " + str(ticks) + " " + str(ran) + " " + str(eliminated)]
