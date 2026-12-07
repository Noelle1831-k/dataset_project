"""State transitions for ADD, MOVE, ATTACK and PICKUP with invariant checks."""

from parser import CmdError, parse_id, parse_int, require_arity
from store import MAX_FIGHTERS, MAX_HP, MAX_ARMOR, WEAPONS, manhattan, weapon_damage, weapon_range


def do_add(arena, history, args):
    require_arity(args, 3)
    fid = parse_id(args[0])
    if arena.find(fid) is not None:
        raise CmdError("DUP")
    if len(arena.fighters) >= MAX_FIGHTERS:
        raise CmdError("FULL")
    x = parse_int(args[1])
    y = parse_int(args[2])
    if x < 0 or y < 0 or x >= arena.width or y >= arena.height:
        raise CmdError("RANGE")
    history.push(arena)
    arena.add(fid, x, y)
    return ["OK ADD %s %d %d %d" % (fid, x, y, MAX_HP)]


def do_move(arena, history, args):
    require_arity(args, 3)
    fid = parse_id(args[0])
    fighter = arena.find(fid)
    if fighter is None:
        raise CmdError("ID")
    if not fighter["alive"]:
        raise CmdError("DEAD")
    dx = parse_int(args[1])
    dy = parse_int(args[2])
    if dx < -8 or dx > 8 or dy < -8 or dy > 8:
        raise CmdError("ARG")
    nx = fighter["x"] + dx
    ny = fighter["y"] + dy
    if nx < 0:
        nx = 0
    if ny < 0:
        ny = 0
    if nx >= arena.width:
        nx = arena.width - 1
    if ny >= arena.height:
        ny = arena.height - 1
    history.push(arena)
    arena.tick += 1
    arena.moves += 1
    fighter["x"] = nx
    fighter["y"] = ny
    return ["OK MOVE %s %d %d" % (fid, nx, ny)]


def do_attack(arena, history, args):
    require_arity(args, 2)
    aid = parse_id(args[0])
    tid = parse_id(args[1])
    attacker = arena.find(aid)
    if attacker is None:
        raise CmdError("ID")
    target = arena.find(tid)
    if target is None:
        raise CmdError("ID")
    if aid == tid:
        raise CmdError("ARG")
    if not attacker["alive"] or not target["alive"]:
        raise CmdError("DEAD")
    dist = manhattan(attacker["x"], attacker["y"], target["x"], target["y"])
    if dist > weapon_range(attacker["weapon"]):
        raise CmdError("RANGE")
    raw = weapon_damage(attacker["weapon"]) + attacker["kills"] * 2
    absorbed = target["armor"] // 3
    if absorbed > raw // 3:
        absorbed = raw // 3
    dealt = raw - absorbed
    history.push(arena)
    arena.tick += 1
    arena.attacks += 1
    arena.damage += dealt
    target["armor"] -= absorbed
    target["hp"] -= dealt
    lines = []
    if target["hp"] <= 0:
        target["hp"] = 0
        target["alive"] = False
        attacker["kills"] += 1
        arena.kills += 1
        lines.append("ELIM %s %s" % (tid, aid))
    lines.insert(0, "OK ATTACK %s %s %d %d" % (aid, tid, dealt, target["hp"]))
    return lines


def do_pickup(arena, history, args):
    require_arity(args, 2)
    fid = parse_id(args[0])
    kind = args[1]
    if kind not in WEAPONS and kind != "ARMOR" and kind != "MEDKIT":
        raise CmdError("ARG")
    fighter = arena.find(fid)
    if fighter is None:
        raise CmdError("ID")
    if not fighter["alive"]:
        raise CmdError("DEAD")
    history.push(arena)
    arena.tick += 1
    arena.pickups += 1
    if kind == "ARMOR":
        fighter["armor"] += 25
        if fighter["armor"] > MAX_ARMOR:
            fighter["armor"] = MAX_ARMOR
    elif kind == "MEDKIT":
        fighter["hp"] += 30
        if fighter["hp"] > MAX_HP:
            fighter["hp"] = MAX_HP
    else:
        fighter["weapon"] = kind
    return ["OK PICKUP %s %s %d %d %s" % (fid, kind, fighter["hp"], fighter["armor"], fighter["weapon"])]
