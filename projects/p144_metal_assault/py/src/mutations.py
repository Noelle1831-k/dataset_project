"""State transitions for spawning, engaging, reloading and upgrading."""

import parser
import store


def _fail(code):
    return "ERR " + code


def spawn(world, tokens):
    if not parser.has_args(tokens, 4):
        return _fail("ARGS")
    ok, eid = parser.arg_int(tokens, 1)
    if not ok:
        return _fail("ARGS")
    ok, hp = parser.arg_int(tokens, 2)
    if not ok:
        return _fail("ARGS")
    ok, threat = parser.arg_int(tokens, 3)
    if not ok:
        return _fail("ARGS")
    ok, armor = parser.arg_int(tokens, 4)
    if not ok:
        return _fail("ARGS")
    if not parser.in_range(eid, 1, 999) or not parser.in_range(hp, 1, 500):
        return _fail("RANGE")
    if not parser.in_range(threat, 1, 100) or not parser.in_range(armor, 0, 50):
        return _fail("RANGE")
    if store.find_enemy(world, eid) is not None:
        return _fail("DUP_ID")
    world["enemies"].append(store.new_enemy(eid, hp, threat, armor))
    return "OK SPAWN enemy=%d hp=%d threat=%d armor=%d" % (eid, hp, threat, armor)


def engage(world, tokens):
    if not parser.has_args(tokens, 3):
        return _fail("ARGS")
    ok, sid = parser.arg_int(tokens, 1)
    if not ok:
        return _fail("ARGS")
    ok, eid = parser.arg_int(tokens, 2)
    if not ok:
        return _fail("ARGS")
    ok, shots = parser.arg_int(tokens, 3)
    if not ok:
        return _fail("ARGS")
    if not parser.in_range(shots, 1, store.AMMO_MAX):
        return _fail("RANGE")
    soldier = store.find_soldier(world, sid)
    if soldier is None:
        return _fail("NOT_FOUND")
    enemy = store.find_enemy(world, eid)
    if enemy is None:
        return _fail("NOT_FOUND")
    if not enemy["alive"]:
        return _fail("DEAD")
    if shots > soldier["ammo"]:
        return _fail("AMMO")
    used = 0
    total = 0
    killed = False
    while used < shots:
        if enemy["hp"] <= 0:
            break
        soldier["ammo"] -= 1
        soldier["shots"] += 1
        used += 1
        raw = soldier["tier"] * 10 - enemy["armor"]
        if raw < 1:
            raw = 1
        applied = raw
        if applied > enemy["hp"]:
            applied = enemy["hp"]
        enemy["hp"] -= applied
        total += applied
        soldier["score"] += applied
        if enemy["hp"] == 0:
            enemy["alive"] = False
            soldier["kills"] += 1
            soldier["score"] += enemy["threat"] * 10
            killed = True
            break
    status = "KILLED" if killed else "ACTIVE"
    return "OK ENGAGE soldier=%d enemy=%d shots=%d damage=%d enemy_hp=%d %s ammo=%d score=%d" % (
        sid, eid, used, total, enemy["hp"], status, soldier["ammo"], soldier["score"]
    )


def reload(world, tokens):
    if not parser.has_args(tokens, 2):
        return _fail("ARGS")
    ok, sid = parser.arg_int(tokens, 1)
    if not ok:
        return _fail("ARGS")
    ok, rounds = parser.arg_int(tokens, 2)
    if not ok:
        return _fail("ARGS")
    if not parser.in_range(rounds, 1, store.AMMO_MAX):
        return _fail("RANGE")
    soldier = store.find_soldier(world, sid)
    if soldier is None:
        return _fail("NOT_FOUND")
    if soldier["ammo"] + rounds > store.AMMO_MAX:
        return _fail("AMMO_CAP")
    cost = rounds * 3
    if world["funds"] < cost:
        return _fail("FUNDS")
    world["funds"] -= cost
    soldier["ammo"] += rounds
    return "OK RELOAD soldier=%d ammo=%d funds=%d" % (sid, soldier["ammo"], world["funds"])


def upgrade(world, tokens):
    if not parser.has_args(tokens, 1):
        return _fail("ARGS")
    ok, sid = parser.arg_int(tokens, 1)
    if not ok:
        return _fail("ARGS")
    soldier = store.find_soldier(world, sid)
    if soldier is None:
        return _fail("NOT_FOUND")
    if soldier["tier"] >= store.MAX_TIER:
        return _fail("MAX_TIER")
    cost = 40 * soldier["tier"]
    if world["funds"] < cost:
        return _fail("FUNDS")
    world["funds"] -= cost
    soldier["tier"] += 1
    return "OK UPGRADE soldier=%d tier=%d funds=%d" % (sid, soldier["tier"], world["funds"])
