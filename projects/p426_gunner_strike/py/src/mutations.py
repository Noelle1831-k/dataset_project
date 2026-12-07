"""Validated state transitions: init, spawn, fire, move and upgrade."""

import parser
import store
import history


def do_init(state, args):
    if len(args) != 2:
        return "ERR ARG"
    hp = parser.parse_int(args[0])
    ammo = parser.parse_int(args[1])
    if hp is None or ammo is None:
        return "ERR ARG"
    if hp < 1 or hp > 1000:
        return "ERR RANGE"
    if ammo < 0 or ammo > 500:
        return "ERR RANGE"
    store.reset_state(state, hp, ammo)
    return "INIT {0} {1}".format(hp, ammo)


def do_spawn(state, args):
    if len(args) != 4:
        return "ERR ARG"
    if not state["init"]:
        return "ERR NOINIT"
    eid = parser.parse_id(args[0])
    if eid is None:
        return "ERR ID"
    if store.find_enemy(state, eid) >= 0:
        return "ERR DUP"
    hp = parser.parse_int(args[1])
    armor = parser.parse_int(args[2])
    reward = parser.parse_int(args[3])
    if hp is None or armor is None or reward is None:
        return "ERR ARG"
    if hp < 1 or hp > 9999:
        return "ERR RANGE"
    if armor < 0 or armor > 999:
        return "ERR RANGE"
    if reward < 0 or reward > 9999:
        return "ERR RANGE"
    if store.roster_size(state) >= store.MAX_ENEMIES:
        return "ERR CAP"
    history.push(state)
    index = store.add_enemy(state, eid, hp, armor, reward)
    return "SPAWN {0} {1}".format(eid, index + 1)


def do_fire(state, args):
    if len(args) != 2:
        return "ERR ARG"
    if not state["init"]:
        return "ERR NOINIT"
    if state["hp"] <= 0:
        return "ERR DEAD"
    spec = parser.weapon_spec(args[1])
    if spec is None:
        return "ERR WEAPON"
    index = store.find_enemy(state, args[0])
    if index < 0:
        return "ERR NOENT"
    target = state["enemies"][index]
    if not target["alive"]:
        return "ERR DEADTARGET"
    cost = spec[0]
    base = spec[1]
    if state["ammo"] < cost:
        return "ERR AMMO"
    history.push(state)
    state["ammo"] -= cost
    state["tick"] += 1
    damage = base + state["power"] * 9 - target["armor"]
    if damage < 1:
        damage = 1
    target["hp"] -= damage
    if target["hp"] <= 0:
        target["hp"] = 0
        target["alive"] = False
        state["kills"] += 1
        state["combo"] += 1
        if state["combo"] > state["best"]:
            state["best"] = state["combo"]
        bonus = target["reward"] + state["combo"] * 5
        state["score"] += bonus
        return "HIT {0} {1} DOWN {2} {3}".format(args[0], damage, bonus, state["score"])
    state["combo"] = 0
    retaliation = 3 + target["maxhp"] // 10 + target["armor"] // 4 - state["armor"] * 3
    if retaliation > 0:
        state["hp"] -= retaliation
        if state["hp"] < 0:
            state["hp"] = 0
    return "HIT {0} {1} HP {2} SELF {3}".format(
        args[0], damage, target["hp"], state["hp"])



def do_move(state, args):
    if len(args) != 1:
        return "ERR ARG"
    if not state["init"]:
        return "ERR NOINIT"
    if state["hp"] <= 0:
        return "ERR DEAD"
    delta = parser.parse_int(args[0])
    if delta is None or delta == 0:
        return "ERR ARG"
    if delta > 50 or delta < -50:
        return "ERR RANGE"
    next_x = state["x"] + delta
    if next_x < -store.X_LIMIT or next_x > store.X_LIMIT:
        return "ERR BOUNDS"
    history.push(state)
    state["x"] = next_x
    state["tick"] += 1
    return "MOVE {0} {1}".format(next_x, state["tick"])


def do_upgrade(state, args):
    if len(args) != 1:
        return "ERR ARG"
    if not state["init"]:
        return "ERR NOINIT"
    ability = args[0]
    key = parser.ability_key(ability)
    if key is None:
        return "ERR ABILITY"
    rank = state[key]
    if rank >= 3:
        return "ERR MAX"
    cost = parser.upgrade_cost(ability, rank)
    if state["score"] < cost:
        return "ERR FUNDS"
    history.push(state)
    state["score"] -= cost
    state[key] += 1
    if ability == "armor":
        state["maxhp"] += 20
        state["hp"] += 20
        if state["hp"] > state["maxhp"]:
            state["hp"] = state["maxhp"]
    elif ability == "ammo":
        state["ammo"] += 20
    state["tick"] += 1
    return "UPGRADE {0} {1} {2} {3}".format(ability, rank + 1, cost, state["score"])
