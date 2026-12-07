"""Mutating command handlers: INIT, SPAWN, ENGAGE, COVER and STEP."""

from parser import parse_int, valid_id, token_upper
from store import (
    MAX_ARMOR, MAX_AMMO, MAX_ENEMIES, MAX_HP, MAX_TICKS, TYPE_STATS,
    WEAPON_STATS, can_spawn, find_enemy, find_index, total_threat,
)
from history import push_history

MAX_ENEMY_HP = 9999
MAX_THREAT = 999


def int_arg(tok, low, high):
    ok, value = parse_int(tok)
    if not ok:
        return (0, "ERR ARG_TYPE")
    if value < low or value > high:
        return (0, "ERR ARG_RANGE")
    return (value, "")


def cmd_init(state, args):
    if len(args) != 4:
        return "ERR ARG_COUNT"
    hp, err = int_arg(args[0], 1, MAX_HP)
    if err != "":
        return err
    ammo, err = int_arg(args[1], 1, MAX_AMMO)
    if err != "":
        return err
    armor, err = int_arg(args[2], 0, MAX_ARMOR)
    if err != "":
        return err
    weapon = token_upper(args[3])
    if weapon not in WEAPON_STATS:
        return "ERR ARG_TYPE"
    state["init"] = True
    state["hp"] = hp
    state["max_hp"] = hp
    state["ammo"] = ammo
    state["ammo_cap"] = ammo
    state["armor"] = armor
    state["weapon"] = weapon
    state["cover"] = 0
    state["tick"] = 0
    state["score"] = 0
    state["kills"] = 0
    state["shots"] = 0
    state["status"] = "ACTIVE"
    state["enemies"] = []
    del state["history"][:]
    return "OK INIT hp=%d ammo=%d armor=%d weapon=%s" % (
        hp, ammo, armor, weapon)


def cmd_spawn(state, args):
    if len(args) != 4:
        return "ERR ARG_COUNT"
    eid = args[0]
    if not valid_id(eid):
        return "ERR BAD_ID"
    etype = token_upper(args[1])
    if etype not in TYPE_STATS:
        return "ERR ARG_TYPE"
    hp, err = int_arg(args[2], 1, MAX_ENEMY_HP)
    if err != "":
        return err
    threat, err = int_arg(args[3], 0, MAX_THREAT)
    if err != "":
        return err
    if find_enemy(state, eid) is not None:
        return "ERR DUP_ID"
    if not can_spawn(state):
        return "ERR CAPACITY"
    push_history(state, "SPAWN")
    enemy = {
        "id": eid,
        "etype": etype,
        "hp": hp,
        "max_hp": hp,
        "threat": threat,
        "alive": True,
        "spawned": state["tick"],
        "order": len(state["enemies"]),
    }
    state["enemies"].append(enemy)
    return "OK SPAWN id=%s type=%s hp=%d threat=%d active=%d" % (
        eid, etype, hp, threat, _active(state))


def _active(state):
    count = 0
    for enemy in state["enemies"]:
        if enemy["alive"]:
            count += 1
    return count


def cmd_engage(state, args):
    if len(args) != 1:
        return "ERR ARG_COUNT"
    if not valid_id(args[0]):
        return "ERR BAD_ID"
    if state["status"] != "ACTIVE":
        return "ERR AGENT_DOWN"
    enemy = find_enemy(state, args[0])
    if enemy is None:
        return "ERR NO_TARGET"
    if not enemy["alive"]:
        return "ERR DEAD_TARGET"
    weapon = WEAPON_STATS[state["weapon"]]
    if state["ammo"] < weapon["cost"]:
        return "ERR NO_AMMO"
    push_history(state, "ENGAGE")
    damage = weapon["power"] + TYPE_STATS[enemy["etype"]]["weak"]
    state["ammo"] -= weapon["cost"]
    state["shots"] += 1
    state["score"] += damage // 5
    enemy["hp"] -= damage
    killed = 0
    if enemy["hp"] <= 0:
        enemy["hp"] = 0
        enemy["alive"] = False
        killed = 1
        state["kills"] += 1
        state["score"] += TYPE_STATS[enemy["etype"]]["reward"]
    else:
        state["score"] += 0
    return "OK ENGAGE id=%s dmg=%d hp=%d killed=%d score=%d ammo=%d" % (
        enemy["id"], damage, enemy["hp"], killed, state["score"], state["ammo"])


def cmd_cover(state, args):
    if len(args) != 1:
        return "ERR ARG_COUNT"
    if state["status"] != "ACTIVE":
        return "ERR AGENT_DOWN"
    stance = token_upper(args[0])
    if stance == "ON":
        value = 1
    elif stance == "OFF":
        value = 0
    elif stance == "TOGGLE":
        value = 1 - state["cover"]
    else:
        return "ERR BAD_STANCE"
    push_history(state, "COVER")
    state["cover"] = value
    return "OK COVER cover=%d" % value


def cmd_step(state, args):
    if len(args) != 1:
        return "ERR ARG_COUNT"
    ticks, err = int_arg(args[0], 1, MAX_TICKS)
    if err != "":
        return err
    if state["status"] != "ACTIVE":
        return "ERR AGENT_DOWN"
    push_history(state, "STEP")
    done = 0
    while done < ticks:
        state["tick"] += 1
        done += 1
        if state["cover"] == 1 and state["ammo"] < state["ammo_cap"]:
            state["ammo"] += 1
        raw = total_threat(state)
        if state["cover"] == 1:
            raw = raw * 6 // 10
        absorbed = state["armor"]
        if absorbed > raw:
            absorbed = raw
        state["armor"] -= absorbed
        state["hp"] -= raw - absorbed
        if state["hp"] <= 0:
            state["hp"] = 0
            state["status"] = "DOWN"
            break
    return "OK STEP ticks=%d hp=%d armor=%d ammo=%d tick=%d status=%s" % (
        done, state["hp"], state["armor"], state["ammo"], state["tick"],
        state["status"])


def cmd_despawn(state, args):
    if len(args) != 1:
        return "ERR ARG_COUNT"
    if not valid_id(args[0]):
        return "ERR BAD_ID"
    enemy = find_enemy(state, args[0])
    if enemy is None:
        return "ERR NO_TARGET"
    push_history(state, "DESPAWN")
    index = find_index(state, args[0])
    del state["enemies"][index]
    return "OK DESPAWN id=%s active=%d" % (args[0], _active(state))
